#pragma once

#include <QString>
#include <QStringList>
#include <memory>
#include <vector>
#include <functional>
#include <boost/asio/awaitable.hpp>
#include "IMSDKTypes.h"

// 前向声明管理器类
class IMAuthManager;
class IMMessageManager;
class IMConversationManager;

namespace roc::imsdk::model {
class MessageModel;
}

/**
 * @brief IM SDK 管理器（纯 C++ Wrapper + 协程）
 * 
 * 使用 C++20 协程处理请求-响应型 API
 * 使用回调处理持续事件流（如收到新消息）
 */
class IMSDKManager {
public:
    // ========== 事件流回调类型（持续接收）==========
    // 消息接收回调（直接传递 MessageModel 智能指针）
    using MessageReceivedCallback = std::function<void(
        std::shared_ptr<const roc::imsdk::model::MessageModel> message
    )>;

public:
    IMSDKManager();
    ~IMSDKManager();

    // 检查是否已登录
    bool is_logged_in() const;
    QString get_current_user_id() const;

    // ========== 初始化 ==========
    void initialize();
    
    // ========== 获取 io_context（供 ViewModel 使用）==========
    std::shared_ptr<boost::asio::io_context> get_net_io_context() const;
    std::shared_ptr<boost::asio::io_context> get_sdk_io_context() const;
    
    // ========== 协程 API（请求-响应型）==========
    // 登录（返回结果）
    boost::asio::awaitable<LoginResult> login(const QString& user_id, 
                                              const QString& app_id, 
                                              const QString& device_id, 
                                              const QString& token);
    
    // 登出
    boost::asio::awaitable<void> logout();
    
    // 发送消息（返回完整的 SendMessageResponse）
    boost::asio::awaitable<std::shared_ptr<roc::imsdk::model::SendMessageResponse>> 
        send_message(const QString& to_user_id, const QString& content, bool is_group = false);
    
    // 进入会话（拉取历史消息，返回消息列表）
    boost::asio::awaitable<std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>> 
        enter_chat(const QString& conversation_id);
    
    // 获取会话列表（返回列表）
    boost::asio::awaitable<QStringList> fetch_conversations();
    
    // ========== 事件流回调注入（持续接收）==========
    // 收到新消息（持续事件流，需要回调）
    void set_message_received_callback(MessageReceivedCallback callback) { 
        m_message_received_callback = callback; 
    }

private:
    void setup_managers();
    void cleanup();

    // 触发事件流回调
    void trigger_message_received_callback(std::shared_ptr<const roc::imsdk::model::MessageModel> message);

private:
    // 各功能管理器（不再拥有线程池，使用全局单例）
    std::unique_ptr<IMAuthManager> m_auth_manager;
    std::unique_ptr<IMMessageManager> m_message_manager;
    std::unique_ptr<IMConversationManager> m_conversation_manager;
    
    // 事件流回调
    MessageReceivedCallback m_message_received_callback;
    
    // 状态
    bool m_is_initialized = false;
};
