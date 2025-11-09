#pragma once

#include <QString>
#include <memory>
#include <vector>
#include <functional>
#include <boost/asio/io_context.hpp>
#include <boost/asio/awaitable.hpp>
#include "IMSDKTypes.h"

// 前向声明
namespace roc {
namespace imsdk {
class IMSDK;
namespace model {
class MessageModel;
class OnMessageResult;
} // namespace model
} // namespace imsdk
} // namespace roc

/**
 * @brief 消息管理器（纯 C++ + 协程）
 * 
 * 请求-响应型 API 使用协程
 * 持续事件流使用回调
 */
class IMMessageManager {
public:
    // 消息接收回调类型（直接传递 MessageModel 智能指针）
    using MessageReceivedCallback = std::function<void(
        std::shared_ptr<const roc::imsdk::model::MessageModel> message
    )>;

public:
    explicit IMMessageManager(std::shared_ptr<boost::asio::io_context> net_io_context);
    ~IMMessageManager() = default;

    // 设置 SDK 实例（弱引用）
    void set_sdk(std::weak_ptr<roc::imsdk::IMSDK> sdk);
    
    // 注册消息接收回调
    void register_message_callback();
    
    // ========== 协程 API ==========
    // 发送消息（返回完整的 SendMessageResponse）
    boost::asio::awaitable<std::shared_ptr<roc::imsdk::model::SendMessageResponse>> 
        send_message(const QString& to_user_id, const QString& content, bool is_group = false);
    
    // 进入会话（拉取历史消息，返回消息列表）
    boost::asio::awaitable<std::vector<std::shared_ptr<const roc::imsdk::model::MessageModel>>> 
        enter_chat(const QString& conversation_id);
    
    // ========== 事件流回调 ==========
    void set_message_received_callback(MessageReceivedCallback callback) { 
        m_message_received_callback = callback; 
    }

private:
    void handle_on_message_result(roc::imsdk::model::OnMessageResult result);
    
    template<typename T>
    void process_messages(const std::vector<std::shared_ptr<T>>& messages);
    
    std::shared_ptr<roc::imsdk::IMSDK> get_sdk() const;

private:
    std::weak_ptr<roc::imsdk::IMSDK> m_sdk;
    std::shared_ptr<boost::asio::io_context> m_net_io_context;
    
    MessageReceivedCallback m_message_received_callback;
};
