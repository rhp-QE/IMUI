#include "IMSDKManager.h"
#include "IMThreadPoolManager.h"
#include "IMAuthManager.h"
#include "IMMessageManager.h"
#include "IMConversationManager.h"

#include <QDebug>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/use_awaitable.hpp>

IMSDKManager::IMSDKManager()
{
    qDebug() << "IMSDKManager instance created";
    setup_managers();
}

IMSDKManager::~IMSDKManager()
{
    qDebug() << "IMSDKManager instance destroyed";
    cleanup();
}

void IMSDKManager::setup_managers()
{
    m_auth_manager = std::make_unique<IMAuthManager>();
}

bool IMSDKManager::is_logged_in() const
{
    return m_auth_manager && m_auth_manager->is_logged_in();
}

QString IMSDKManager::get_current_user_id() const
{
    return m_auth_manager ? m_auth_manager->get_current_user_id() : QString();
}

std::shared_ptr<boost::asio::io_context> IMSDKManager::get_net_io_context() const
{
    return IMThreadPoolManager::instance().get_net_io_context();
}

std::shared_ptr<boost::asio::io_context> IMSDKManager::get_sdk_io_context() const
{
    return IMThreadPoolManager::instance().get_sdk_io_context();
}

void IMSDKManager::initialize()
{
    if (m_is_initialized) {
        qDebug() << "SDK already initialized";
        return;
    }

    qDebug() << "Initializing IM SDK...";

    // 初始化全局线程池（单例）
    IMThreadPoolManager::instance().initialize();
    
    // 创建消息和会话管理器（使用全局 io_context）
    auto net_io_context = IMThreadPoolManager::instance().get_net_io_context();
    m_message_manager = std::make_unique<IMMessageManager>(net_io_context);
    m_conversation_manager = std::make_unique<IMConversationManager>(net_io_context);
    
    // 设置消息接收回调（直接传递 MessageModel 智能指针）
    m_message_manager->set_message_received_callback(
        [this](std::shared_ptr<const roc::imsdk::model::MessageModel> message) {
            trigger_message_received_callback(message);
        }
    );

    m_is_initialized = true;
    qDebug() << "SDK initialized successfully";
}

// ========== 协程 API 实现 ==========

boost::asio::awaitable<LoginResult> IMSDKManager::login(const QString& user_id, 
                                                        const QString& app_id,
                                                        const QString& device_id, 
                                                        const QString& token)
{
    if (!m_is_initialized) {
        qWarning() << "SDK not initialized";
        co_return LoginResult{false, "SDK not initialized"};
    }

    auto net_io_context = IMThreadPoolManager::instance().get_net_io_context();
    auto sdk_io_context = IMThreadPoolManager::instance().get_sdk_io_context();

    // 调用 AuthManager 的协程登录
    auto result = co_await m_auth_manager->login(user_id, app_id, device_id, token, 
                                                net_io_context, sdk_io_context);
    
    if (result.success) {
        // 登录成功后注入 SDK 到其他管理器
        auto sdk = m_auth_manager->get_sdk();
        m_message_manager->set_sdk(sdk);
        m_message_manager->register_message_callback();
        m_conversation_manager->set_sdk(sdk);
                }
    
    co_return result;
}

boost::asio::awaitable<void> IMSDKManager::logout()
{
    if (!m_auth_manager) {
        co_return;
    }
    
    co_await m_auth_manager->logout();
    }

boost::asio::awaitable<std::shared_ptr<roc::imsdk::model::SendMessageResponse>> 
IMSDKManager::send_message(const QString& to_user_id, const QString& content, bool is_group)
{
    if (!is_logged_in()) {
        qWarning() << "Not logged in";
        co_return nullptr;
    }

    if (!m_message_manager) {
        qWarning() << "Message manager not initialized";
        co_return nullptr;
    }

    auto response = co_await m_message_manager->send_message(to_user_id, content, is_group);
    co_return response;
}

boost::asio::awaitable<std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>> 
IMSDKManager::enter_chat(const QString& conversation_id)
{
    if (!is_logged_in() || !m_message_manager) {
        co_return std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>();
    }
    
    auto messages = co_await m_message_manager->enter_chat(conversation_id);
    co_return messages;
}

boost::asio::awaitable<QStringList> IMSDKManager::fetch_conversations()
{
    if (!is_logged_in() || !m_conversation_manager) {
        co_return QStringList();
            }

    auto result = co_await m_conversation_manager->fetch_conversations();
    co_return result;
}

void IMSDKManager::cleanup()
{
    qDebug() << "Cleaning up SDK resources...";

    // 释放管理器（不清理全局线程池，由应用程序退出时清理）
    m_conversation_manager.reset();
    m_message_manager.reset();
    m_auth_manager.reset();
    
    m_is_initialized = false;
    qDebug() << "SDK resources cleaned up";
    }

void IMSDKManager::trigger_message_received_callback(std::shared_ptr<const roc::imsdk::model::MessageModel> message)
{
    if (m_message_received_callback) {
        m_message_received_callback(message);
}
}
