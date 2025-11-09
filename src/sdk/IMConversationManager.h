#pragma once

#include <QString>
#include <QStringList>
#include <memory>
#include <boost/asio/io_context.hpp>
#include <boost/asio/awaitable.hpp>

// 前向声明
namespace roc {
namespace imsdk {
class IMSDK;
} // namespace imsdk
} // namespace roc

/**
 * @brief 会话管理器（纯 C++ + 协程）
 * 
 * 使用协程处理会话列表获取
 */
class IMConversationManager {
public:
    explicit IMConversationManager(std::shared_ptr<boost::asio::io_context> net_io_context);
    ~IMConversationManager() = default;

    // 设置 SDK 实例（弱引用）
    void set_sdk(std::weak_ptr<roc::imsdk::IMSDK> sdk);
    
    // 获取会话列表（协程，返回结果）
    boost::asio::awaitable<QStringList> fetch_conversations();

private:
    std::shared_ptr<roc::imsdk::IMSDK> get_sdk() const;

private:
    std::weak_ptr<roc::imsdk::IMSDK> m_sdk;
    std::shared_ptr<boost::asio::io_context> m_net_io_context;
};
