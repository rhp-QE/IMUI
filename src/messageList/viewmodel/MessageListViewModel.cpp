#include "MessageListViewModel.h"
#include "../../sdk/IMSDKManager.h"
#include "../../sdk/IMThreadPoolManager.h"
#include <imsdk/src/include/model/message/MessageModel.h>
#include <QDateTime>
#include <QDebug>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>

MessageListViewModel::MessageListViewModel(MessageListUIState *messageUIState,
                                           ChatListUIState *chatUIState,
                                           std::shared_ptr<IMSDKManager> sdkManager,
                                           QObject *parent)
    : QObject(parent)
    , m_messageUIState(messageUIState)
    , m_chatUIState(chatUIState)
    , m_sdk_manager(sdkManager)  // 存储为弱指针
{
    // ========== 注入回调到 UIState ==========
    m_messageUIState->inject_send_message([this](const QString &content) {
        handleSendMessage(content);
    });
    
    m_messageUIState->inject_load_messages([this](const QString &chatId) {
        handleLoadMessages(chatId);
    });
    
    // 监听会话切换 - 切换会话时调用 enter_chat 拉取历史消息
    connect(m_chatUIState, &ChatListUIState::currentChatIdChanged, this, [this]() {
        QString chatId = m_chatUIState->currentChatId();
        if (!chatId.isEmpty()) {
            qDebug() << "Chat switched to:" << chatId << ", loading messages...";
            loadMessagesForChat(chatId);
        }
    });
}

void MessageListViewModel::handleSendMessage(const QString &content)
{
    if (content.isEmpty())
        return;

    QString chatId = m_messageUIState->chatId();
    if (chatId.isEmpty()) {
        qWarning() << "No chat selected, cannot send message";
        return;
    }
    
    // ⚠️ 关键：从会话ID提取对方用户ID
    // 会话ID格式：0:1:user1:user2
    // 需要找到不是当前用户的那个用户ID
    QString to_user_id = extract_other_user_id(chatId);
    if (to_user_id.isEmpty()) {
        qWarning() << "Cannot extract to_user_id from chatId:" << chatId;
        return;
    }
    
    qDebug() << "Sending message to user:" << to_user_id << "in chat:" << chatId;
    
    QString timestamp = QDateTime::currentDateTime().toString("HH:mm");
    
    // ⚠️ 关键：不做乐观更新！
    // 等待 SDK 消息回调返回，使用真实的 client_order_index
    // 自己发的消息也会通过 on_messagee 回调返回，包含正确的 orderIndex
    
    // 更新会话列表的最后一条消息（乐观更新会话预览）
    int chatIndex = -1;
    ChatUIState *chat = m_chatUIState->findChatById(chatId, chatIndex);
    if (chat) {
        m_chatUIState->begin_update();
        chat->setLastMessage(content);
        chat->setTimestamp(timestamp);
        chat->set_last_message_time(QDateTime::currentMSecsSinceEpoch());
        m_chatUIState->sort_chats_internal();
        m_chatUIState->end_update();
    }
    
    // 使用全局 io_context 运行协程发送消息
    auto sdk_manager_weak = m_sdk_manager;
    auto messageUIState = m_messageUIState;
    auto io_context = IMThreadPoolManager::instance().get_net_io_context();
    
    // ⚠️ 关键：捕获 weak_ptr，执行时检查并转为 shared_ptr
    boost::asio::co_spawn(*io_context, 
        [sdk_manager_weak, to_user_id, content, chatId, messageUIState]() -> boost::asio::awaitable<void> {
        // ⚠️ 关键：lock() 检查 SDKManager 是否还存活
        auto sdk_manager = sdk_manager_weak.lock();
        if (!sdk_manager) {
            qWarning() << "SDKManager已销毁，取消send_message操作";
            co_return;
        }
        
        try {
            qDebug() << "🚀 Calling SDK send_message, to_user_id:" << to_user_id;
            auto response = co_await sdk_manager->send_message(to_user_id, content, false);
            
            qDebug() << "📬 send_message returned, response ptr:" << (void*)response.get();
            if (response) {
                qDebug() << "   is_success=" << response->is_success;
                qDebug() << "   msg ptr=" << (void*)response->msg.get();
                if (!response->error_msg.empty()) {
                    qDebug() << "   error_msg=" << QString::fromStdString(response->error_msg);
                }
            }
            
            // ⚠️ 关键：只检查 msg 是否存在，不检查 is_success（SDK 可能设置错误）
            if (response && response->msg) {
                qDebug() << "✅ Message sent, msg_id=" << QString::fromStdString(response->msg->client_msg_id())
                         << "order_index=" << response->msg->client_order_index();
                
                // ⚠️ 关键：直接使用 SDK 返回的 MessageModel 添加到 UI（包含真实 orderIndex）
                // 转换为 const 指针
                std::shared_ptr<const roc::imsdk::model::MessageModel> const_msg = response->msg;
                
                // 切换到主线程添加消息
                qDebug() << "🔄 Preparing to add sent message to UI...";
                QMetaObject::invokeMethod(messageUIState, [messageUIState, const_msg, chatId, sdk_manager_weak]() {
                    qDebug() << "🔵 In main thread, adding sent message to UI";
                    
                    // 检查是否还是当前会话
                    QString current_chat = messageUIState->chatId();
                    qDebug() << "   Current chat:" << current_chat << "Expected:" << chatId;
                    
                    if (current_chat != chatId) {
                        qWarning() << "⚠️ Chat switched, ignoring sent message. Current:" << current_chat << "Expected:" << chatId;
                        return;
                    }
                    
                    // 获取当前用户ID
                    QString current_user_id;
                    if (auto sdk = sdk_manager_weak.lock()) {
                        current_user_id = sdk->get_current_user_id();
                    }
                    
                    // 提取消息字段
                    QString message_id = QString::fromStdString(const_msg->client_msg_id());
                    QString content = QString::fromStdString(const_msg->content());
                    QString from_user_id = QString::fromStdString(const_msg->from_user_id());
                    qint64 order_index = const_msg->client_order_index();
                    QString timestamp = QDateTime::currentDateTime().toString("HH:mm");
                    
                    // 判断是否是自己发的
                    bool isSelf = (from_user_id == current_user_id);
                    
                    qDebug() << "   Creating MessageUIState: from=" << from_user_id << "isSelf=" << isSelf << "orderIndex=" << order_index;
                    
                    MessageUIState *sentMsg = new MessageUIState(
                        message_id,
                        isSelf ? "self" : from_user_id,
                        isSelf ? "我" : from_user_id,
                        content,
                        timestamp,
                        isSelf,
                        0,
                        order_index,  // ⚠️ 使用真实的 client_order_index
                        messageUIState
                    );
                    
                    messageUIState->insertMessageSorted(sentMsg);
                    qDebug() << "💬✅ Sent message added to UI successfully, order_index:" << order_index;
                }, Qt::QueuedConnection);
                
            } else {
                QString error = response ? QString::fromStdString(response->error_msg) : "Unknown error";
                qWarning() << "Failed to send message:" << error;
            }
        } catch (const std::exception& e) {
            qCritical() << "Exception in send_message:" << e.what();
        }
        co_return;
    }, boost::asio::detached);
}

void MessageListViewModel::handleLoadMessages(const QString &chatId)
{
    loadMessagesForChat(chatId);
}

void MessageListViewModel::loadMessagesForChat(const QString &chatId)
{
    qDebug() << "MessageListViewModel::loadMessagesForChat:" << chatId;
    
    // 查找会话信息
    int chatIndex = -1;
    ChatUIState *chat = m_chatUIState->findChatById(chatId, chatIndex);
    
    if (chat) {
        // ⚠️ 关键：先设置会话信息，再清空消息（避免 QML 绑定问题）
        m_messageUIState->setChatId(chatId);
        m_messageUIState->setChatName(chat->chatName());
        m_messageUIState->setIsOnline(chat->isOnline());
        
        // 清空当前消息（在主线程）
        m_messageUIState->clearMessages();
        
        // 调用 SDK 的 enter_chat 拉取历史消息（真实数据）
        auto sdk_manager_weak = m_sdk_manager;
        auto io_context = IMThreadPoolManager::instance().get_net_io_context();
        
        // ⚠️ 关键：捕获 weak_ptr，执行时检查并转为 shared_ptr
        boost::asio::co_spawn(*io_context, 
            [sdk_manager_weak, chatId, messageUIState = m_messageUIState]() -> boost::asio::awaitable<void> {
            // ⚠️ 关键：lock() 检查 SDKManager 是否还存活
            auto sdk_manager = sdk_manager_weak.lock();
            if (!sdk_manager) {
                qWarning() << "SDKManager已销毁，取消enter_chat操作";
                co_return;
            }
            
            try {
                qDebug() << "Calling SDK enter_chat for:" << chatId;
                auto messages = co_await sdk_manager->enter_chat(chatId);
                qDebug() << "Successfully loaded" << messages.size() << "history messages for chat:" << chatId;
                
                // ⚠️ 关键：必须按值捕获 messages、chatId 和 sdk_manager_weak，避免悬空引用
                // 同时需要检查是否还是当前会话（用户可能已切换）
                QMetaObject::invokeMethod(messageUIState, [messageUIState, messages, chatId, sdk_manager_weak]() {
                    // ⚠️ 关键：检查是否还是当前会话（用户可能已切换到别的会话）
                    if (messageUIState->chatId() != chatId) {
                        qDebug() << "User switched chat, ignoring history messages for:" << chatId;
                        return;
                    }
                    
                    // 获取当前用户ID用于判断是否是自己发的
                    QString current_user_id;
                    if (auto sdk = sdk_manager_weak.lock()) {
                        current_user_id = sdk->get_current_user_id();
                    }
                    
                    qDebug() << "Adding" << messages.size() << "history messages to UI for chat:" << chatId << "current_user:" << current_user_id;
                    
                    for (const auto& msg : messages) {
                        // 提取字段
                        QString message_id = QString::fromStdString(msg->client_msg_id());
                        QString content = QString::fromStdString(msg->content());
                        QString from_user_id = QString::fromStdString(msg->from_user_id());
                        qint64 order_index = msg->client_order_index();
                        QString timestamp = QDateTime::currentDateTime().toString("HH:mm");
                        
                        // ⚠️ 关键：判断是否是自己发的
                        bool isSelf = (from_user_id == current_user_id);
                        
                        MessageUIState *historyMsg = new MessageUIState(
                            message_id,
                            isSelf ? "self" : from_user_id,
                            isSelf ? "我" : from_user_id,  // ⚠️ 直接显示用户ID，不加前缀
                            content,
                            timestamp,
                            isSelf,
                            0,  // 文本消息
                            order_index,
                            messageUIState  // ⚠️ 使用捕获的参数，不用 this->m_messageUIState
                        );
                        
                        // 按 orderIndex 排序插入
                        messageUIState->insertMessageSorted(historyMsg);
                    }
                    
                    qDebug() << "All history messages added to UI";
                }, Qt::QueuedConnection);
                
            } catch (const std::exception& e) {
                qCritical() << "Failed to load history messages:" << e.what();
            }
            co_return;
        }, boost::asio::detached);
    } else {
        qWarning() << "Chat not found for chatId:" << chatId;
    }
}

void MessageListViewModel::onMessageReceived(std::shared_ptr<const roc::imsdk::model::MessageModel> message)
{
    if (!message) {
        qWarning() << "Received null message";
        return;
    }
    
    // 从 MessageModel 提取字段
    QString conversation_id = QString::fromStdString(message->conversation_id());
    QString message_id = QString::fromStdString(message->client_msg_id());
    QString content = QString::fromStdString(message->content());
    QString from_user_id = QString::fromStdString(message->from_user_id());
    QString to_user_id = QString::fromStdString(message->to_user_id());
    qint64 order_index = message->client_order_index();  // ⚠️ 用于排序
    
    qDebug() << "📬 MessageListViewModel::onMessageReceived:";
    qDebug() << "   conv_id=" << conversation_id;
    qDebug() << "   msg_id=" << message_id;
    qDebug() << "   from=" << from_user_id << "to=" << to_user_id;
    qDebug() << "   order_index=" << order_index;
    qDebug() << "   content=" << content;
    
    // 直接用会话ID匹配
    QString currentChatId = m_messageUIState->chatId();
    
    if (currentChatId.isEmpty()) {
        qDebug() << "No current chat selected, ignoring message";
        return;
    }
    
    // 直接比较会话ID
    if (currentChatId != conversation_id) {
        qDebug() << "Message not for current chat, ignoring. Current:" << currentChatId 
                 << "Message conv_id:" << conversation_id;
        return;
    }
    
    qDebug() << "Message belongs to current chat, adding to UI";
    
    // 获取当前登录用户ID
    QString current_user_id;
    if (auto sdk_manager = m_sdk_manager.lock()) {
        current_user_id = sdk_manager->get_current_user_id();
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("HH:mm");
    
    // ⚠️ 关键：判断是否是自己发的
    bool isSelf = (from_user_id == current_user_id);
    
    qDebug() << "Message isSelf:" << isSelf << "from:" << from_user_id << "current_user:" << current_user_id;
    
    MessageUIState *newMessage = new MessageUIState(
        message_id,
        isSelf ? "self" : from_user_id,
        isSelf ? "我" : from_user_id,  // ⚠️ 直接显示用户ID，不加前缀
        content,
        timestamp,
        isSelf,
        0,  // 文本消息
        order_index,  // ⚠️ 传递 client_order_index
        m_messageUIState
    );
    
    // 按 client_order_index 排序插入（数字越大越靠后）
    m_messageUIState->insertMessageSorted(newMessage);
    qDebug() << "Message added to UI successfully at order_index:" << order_index;
}

void MessageListViewModel::onMessageSent(const QString& messageId)
{
    qDebug() << "Message sent successfully:" << messageId;
    // 可以在这里更新消息状态为"已发送"
}

QString MessageListViewModel::extract_other_user_id(const QString& conversation_id) const
{
    // ⚠️ 关键：从会话ID提取对方用户ID
    // 会话ID格式：0:1:user1:user2 或 0:1:user2:user1
    // 需要找到不是当前用户的那个用户ID
    
    // 获取当前登录用户ID
    auto sdk_manager = m_sdk_manager.lock();
    if (!sdk_manager) {
        qWarning() << "SDKManager 不可用";
        return QString();
    }
    
    QString current_user_id = sdk_manager->get_current_user_id();
    if (current_user_id.isEmpty()) {
        qWarning() << "当前用户ID为空";
        return QString();
    }
    
    // 分割会话ID
    QStringList parts = conversation_id.split(':');
    if (parts.size() < 4) {
        qWarning() << "Invalid conversation_id format:" << conversation_id;
        return QString();
    }
    
    QString user1 = parts[2];  // 第3部分
    QString user2 = parts[3];  // 第4部分
    
    // 返回不是当前用户的那个
    if (user1 == current_user_id) {
        qDebug() << "Extracted to_user_id:" << user2 << "from conv_id:" << conversation_id;
        return user2;
    } else if (user2 == current_user_id) {
        qDebug() << "Extracted to_user_id:" << user1 << "from conv_id:" << conversation_id;
        return user1;
    } else {
        qWarning() << "Current user" << current_user_id << "not found in conversation:" << conversation_id;
        return user1;  // 默认返回第一个
    }
}
