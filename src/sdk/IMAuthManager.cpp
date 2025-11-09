#include "IMAuthManager.h"
#include <QDebug>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/use_awaitable.hpp>

#include <imsdk/src/include/IMSDK.h>
#include <imsdk/src/include/config.h>
#include "src/adapter/log/SpdlogAdapter.h"

IMAuthManager::IMAuthManager()
{
    qDebug() << "IMAuthManager created";
}

IMAuthManager::~IMAuthManager()
{
    // 不在析构中登出，因为协程需要 io_context 运行
}

boost::asio::awaitable<LoginResult> IMAuthManager::login(const QString& user_id, 
                                                         const QString& app_id,
                                                         const QString& device_id, 
                                                         const QString& token,
                                                         std::shared_ptr<boost::asio::io_context> net_io_context,
                                                         std::shared_ptr<boost::asio::io_context> sdk_io_context)
{
    if (m_is_logged_in) {
        qWarning() << "Already logged in";
        co_return LoginResult{true, ""};
    }

    qDebug() << "Logging in with user:" << user_id;
    m_net_io_context = net_io_context;

    try {
        create_sdk_instance();
        setup_logger(user_id, sdk_io_context);
        
        roc::imsdk::Config config;
        config.app_id = app_id.toStdString();
        config.user_device_id = device_id.toStdString();
        config.user_id = user_id.toStdString();
        config.user_token = token.toStdString();
        config.net_io_context = net_io_context;
        config.sdk_io_context = sdk_io_context;
        
        co_await m_sdk->init_sdk(config);

        m_current_user_id = user_id;
        m_is_logged_in = true;

        qDebug() << "Login successful";
        co_return LoginResult{true, ""};

    } catch (const std::exception& e) {
        qCritical() << "Login failed:" << e.what();
        co_return LoginResult{false, QString::fromStdString(e.what())};
    }
}

boost::asio::awaitable<void> IMAuthManager::logout()
{
    if (!m_is_logged_in) {
        qWarning() << "Not logged in";
        co_return;
    }

    qDebug() << "Logging out...";

    try {
        co_await m_sdk->login_out();
        m_is_logged_in = false;
        m_current_user_id.clear();
        qDebug() << "Logout successful";
    } catch (const std::exception& e) {
        qCritical() << "Logout failed:" << e.what();
    }
}

void IMAuthManager::create_sdk_instance()
{
    m_sdk = std::make_shared<roc::imsdk::IMSDK>();
}

void IMAuthManager::setup_logger(const QString& user_id, std::shared_ptr<boost::asio::io_context> sdk_io_context)
{
    m_spdlog_adapter = roc::imsdk::SpdlogAdapter::create(user_id.toStdString() + "_log");
    m_spdlog_adapter->start_periodic_flush_async(sdk_io_context, 1000);
    m_sdk->inject_logger(m_spdlog_adapter->get_logger());
}
