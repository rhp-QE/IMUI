#include "IMMessageManager.h"
#include <QDebug>
#include <QCoreApplication>
#include <QMetaObject>
#include <algorithm>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/use_awaitable.hpp>

#include <imsdk/src/include/IMSDK.h>
#include <imsdk/src/include/model/message/MessageModel.h>

IMMessageManager::IMMessageManager(std::shared_ptr<boost::asio::io_context> net_io_context)
    : m_net_io_context(net_io_context)
{
    qDebug() << "IMMessageManager created";
}

void IMMessageManager::set_sdk(std::weak_ptr<roc::imsdk::IMSDK> sdk)
{
    m_sdk = sdk;
}

std::shared_ptr<roc::imsdk::IMSDK> IMMessageManager::get_sdk() const
{
    auto sdk = m_sdk.lock();
    if (!sdk) {
        qWarning() << "SDK instance is no longer available";
    }
    return sdk;
}

void IMMessageManager::register_message_callback()
{
    auto sdk = get_sdk();
    if (!sdk) {
        qWarning() << "SDK not available, cannot register message callback";
        return;
    }

    qDebug() << "⚠️ Registering SDK on_messagee callback...";
    
    sdk->on_messagee([this](roc::imsdk::model::OnMessageResult result) {
        qDebug() << "🔔 SDK on_messagee callback triggered!";
        handle_on_message_result(std::move(result));
    });
    
    qDebug() << "✅ Message callback registered successfully";
}

void IMMessageManager::handle_on_message_result(roc::imsdk::model::OnMessageResult result)
{
    qDebug() << "📨 Received messages - RealTime:" << result.real_time_msgs.size()
             << "Offline(NotReceived):" << result.offline_not_received_msgs.size()
             << "Offline(Received):" << result.offline_received_msgs.size();

    // 处理实时消息
    if (!result.real_time_msgs.empty()) {
        qDebug() << "🔴 Processing" << result.real_time_msgs.size() << "real-time messages";
    }
    process_messages(result.real_time_msgs);
    
    // 处理离线消息（未接收过）
    if (!result.offline_not_received_msgs.empty()) {
        qDebug() << "📥 Processing" << result.offline_not_received_msgs.size() << "offline messages";
    }
    process_messages(result.offline_not_received_msgs);
}

template<typename T>
void IMMessageManager::process_messages(const std::vector<std::shared_ptr<T>>& messages)
{
    qDebug() << "🔄 process_messages called with" << messages.size() << "messages";
    
    for (const auto& msg : messages) {
        if (m_message_received_callback) {
            qDebug() << "  → Invoking callback for message:" << QString::fromStdString(msg->client_msg_id());
            
            // 直接传递智能指针，切换到主线程
            auto callback = m_message_received_callback;
            
            // 转换为 const 指针（统一类型）
            std::shared_ptr<const roc::imsdk::model::MessageModel> const_msg = msg;
            
            QMetaObject::invokeMethod(QCoreApplication::instance(), 
                [callback, const_msg]() {
                qDebug() << "  ✅ Callback executing in main thread for:" << QString::fromStdString(const_msg->client_msg_id());
                callback(const_msg);
            }, Qt::QueuedConnection);
        } else {
            qWarning() << "⚠️ No message callback registered!";
        }
    }
}

// 显式实例化
template void IMMessageManager::process_messages(const std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>& messages);
template void IMMessageManager::process_messages(const std::vector<std::shared_ptr<roc::imsdk::model::MessageModel>>& messages);

boost::asio::awaitable<std::shared_ptr<roc::imsdk::model::SendMessageResponse>> 
IMMessageManager::send_message(const QString& to_user_id, const QString& content, bool is_group)
{
    auto sdk = get_sdk();
    if (!sdk || !m_net_io_context) {
        qWarning() << "SDK not available";
        co_return nullptr;
    }

    qDebug() << "Sending message to:" << to_user_id;

    try {
        roc::imsdk::model::SendMsgContext context;
        context.content = content.toStdString();
        context.to_user_id = to_user_id.toStdString();
        context.is_group_msg = is_group;

        auto response = co_await sdk->send_message(context,
            [](std::shared_ptr<roc::imsdk::model::SendMessageResponse> response) {
                QString message_id = QString::fromStdString(response->msg->client_msg_id());
                qint64 order_index = response->msg->client_order_index();
                qDebug() << "Message sent callback: msg_id=" << message_id << "order_index=" << order_index;
            });
        
        QString message_id = QString::fromStdString(response->msg->client_msg_id());
        qDebug() << "✅ send_message completed, msg_id=" << message_id 
                 << "order_index=" << response->msg->client_order_index();
        
        // ⚠️ 关键：直接返回完整的 SendMessageResponse（包含完整的 MessageModel）
        co_return response;

    } catch (const std::exception& e) {
        qCritical() << "Send message failed:" << e.what();
        co_return nullptr;
    }
}

boost::asio::awaitable<std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>> 
IMMessageManager::enter_chat(const QString& conversation_id)
{
    auto sdk = get_sdk();
    if (!sdk || !m_net_io_context) {
        qWarning() << "SDK not available";
        co_return std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>();
    }

    qDebug() << "Entering chat:" << conversation_id;

    try {
        auto result = co_await sdk->messages_when_enter_chat(conversation_id.toStdString());
        
        int message_count = result->messages.size();
        qDebug() << "Fetched" << message_count << "messages for conversation:" << conversation_id;
        
        // 转换为 const 指针
        std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>> messages;
        messages.reserve(result->messages.size());
        
        for (const auto& msg : result->messages) {
            messages.push_back(std::const_pointer_cast<const roc::imsdk::model::MessageModel>(msg));
        }
        
        // ⚠️ 按 client_order_index 排序（升序：数字越小越靠前）
        std::sort(messages.begin(), messages.end(), 
            [](const auto& a, const auto& b) {
                return a->client_order_index() < b->client_order_index();
            });
        
        qDebug() << "Messages sorted by client_order_index";
        co_return messages;

    } catch (const std::exception& e) {
        qCritical() << "Enter chat failed:" << e.what();
        co_return std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>();
    }
}
