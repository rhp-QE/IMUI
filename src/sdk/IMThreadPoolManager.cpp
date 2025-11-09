#include "IMThreadPoolManager.h"
#include <QDebug>

IMThreadPoolManager& IMThreadPoolManager::instance()
{
    static IMThreadPoolManager instance;
    return instance;
}

IMThreadPoolManager::IMThreadPoolManager()
{
    qDebug() << "IMThreadPoolManager singleton created";
}

IMThreadPoolManager::~IMThreadPoolManager()
{
    cleanup();
}

void IMThreadPoolManager::initialize()
{
    if (m_is_initialized) {
        qDebug() << "ThreadPool already initialized";
        return;
    }

    qDebug() << "Initializing global thread pool...";
    
    create_io_contexts();
    create_work_guards();
    start_threads();
    
    m_is_initialized = true;
    qDebug() << "Global thread pool initialized successfully";
}

void IMThreadPoolManager::create_io_contexts()
{
    m_net_io_context = std::make_shared<boost::asio::io_context>();
    m_sdk_io_context = std::make_shared<boost::asio::io_context>();
}

void IMThreadPoolManager::create_work_guards()
{
    m_net_work_guard = std::make_unique<boost::asio::executor_work_guard<boost::asio::io_context::executor_type>>(
        boost::asio::make_work_guard(*m_net_io_context));
    m_sdk_work_guard = std::make_unique<boost::asio::executor_work_guard<boost::asio::io_context::executor_type>>(
        boost::asio::make_work_guard(*m_sdk_io_context));
}

void IMThreadPoolManager::start_threads()
{
    // 网络线程
    m_threads.push_back(std::thread([this]() {
        qDebug() << "Network IO thread started";
        m_net_io_context->run();
        qDebug() << "Network IO thread stopped";
    }));

    // SDK 工作线程（3个）
    for (int i = 0; i < 3; ++i) {
        m_threads.push_back(std::thread([this, i]() {
            qDebug() << "SDK IO thread" << i << "started";
            m_sdk_io_context->run();
            qDebug() << "SDK IO thread" << i << "stopped";
        }));
    }
}

void IMThreadPoolManager::stop_threads()
{
    // 等待线程结束
    for (auto& thread : m_threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    m_threads.clear();
}

void IMThreadPoolManager::cleanup()
{
    if (!m_is_initialized) {
        return;
    }

    qDebug() << "Cleaning up global thread pool...";

    // 停止 work guards
    m_net_work_guard.reset();
    m_sdk_work_guard.reset();

    // 停止 io_context
    if (m_net_io_context) {
        m_net_io_context->stop();
    }
    if (m_sdk_io_context) {
        m_sdk_io_context->stop();
    }

    // 等待线程结束
    stop_threads();

    m_net_io_context.reset();
    m_sdk_io_context.reset();
    
    m_is_initialized = false;
    qDebug() << "Global thread pool cleaned up";
}
