#pragma once

#include <memory>
#include <vector>
#include <thread>
#include <boost/asio/io_context.hpp>
#include <boost/asio/executor_work_guard.hpp>

/**
 * @brief 全局线程池管理器（单例模式）
 * 
 * 管理全局的 io_context 和工作线程
 * ViewModel 和 SDKManager 都可以直接访问
 */
class IMThreadPoolManager {
public:
    // 获取单例
    static IMThreadPoolManager& instance();
    
    // 禁用拷贝和赋值
    IMThreadPoolManager(const IMThreadPoolManager&) = delete;
    IMThreadPoolManager& operator=(const IMThreadPoolManager&) = delete;

    // 初始化线程池
    void initialize();
    
    // 清理资源
    void cleanup();
    
    // 获取 io_context（全局访问）
    std::shared_ptr<boost::asio::io_context> get_net_io_context() const { return m_net_io_context; }
    std::shared_ptr<boost::asio::io_context> get_sdk_io_context() const { return m_sdk_io_context; }
    
    // 检查是否已初始化
    bool is_initialized() const { return m_is_initialized; }

private:
    IMThreadPoolManager();  // 私有构造函数
    ~IMThreadPoolManager();
    
    void create_io_contexts();
    void create_work_guards();
    void start_threads();
    void stop_threads();

private:
    // io_context
    std::shared_ptr<boost::asio::io_context> m_net_io_context;
    std::shared_ptr<boost::asio::io_context> m_sdk_io_context;
    
    // Work guards
    std::unique_ptr<boost::asio::executor_work_guard<boost::asio::io_context::executor_type>> m_net_work_guard;
    std::unique_ptr<boost::asio::executor_work_guard<boost::asio::io_context::executor_type>> m_sdk_work_guard;
    
    // 线程池
    std::vector<std::thread> m_threads;
    
    // 状态
    bool m_is_initialized = false;
};
