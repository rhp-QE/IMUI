#pragma once

#include <QString>
#include <memory>
#include <boost/asio/io_context.hpp>
#include <boost/asio/awaitable.hpp>
#include "IMSDKTypes.h"

// 前向声明
namespace roc {
namespace imsdk {
class IMSDK;
class SpdlogAdapter;
} // namespace imsdk
} // namespace roc

/**
 * @brief 认证管理器（纯 C++ + 协程）
 * 
 * 使用协程处理登录/登出
 */
class IMAuthManager {
public:
    IMAuthManager();
    ~IMAuthManager();

    // 登录（协程）
    boost::asio::awaitable<LoginResult> login(const QString& user_id, 
                                              const QString& app_id, 
                                              const QString& device_id, 
                                              const QString& token,
                                              std::shared_ptr<boost::asio::io_context> net_io_context,
                                              std::shared_ptr<boost::asio::io_context> sdk_io_context);
    
    // 登出（协程）
    boost::asio::awaitable<void> logout();
    
    // 获取 SDK 实例
    std::shared_ptr<roc::imsdk::IMSDK> get_sdk() const { return m_sdk; }
    
    // 状态查询
    bool is_logged_in() const { return m_is_logged_in; }
    QString get_current_user_id() const { return m_current_user_id; }

private:
    void create_sdk_instance();
    void setup_logger(const QString& user_id, std::shared_ptr<boost::asio::io_context> sdk_io_context);

private:
    std::shared_ptr<roc::imsdk::IMSDK> m_sdk;
    std::shared_ptr<roc::imsdk::SpdlogAdapter> m_spdlog_adapter;
    
    std::shared_ptr<boost::asio::io_context> m_net_io_context;
    
    bool m_is_logged_in = false;
    QString m_current_user_id;
};
