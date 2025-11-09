#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <memory>
#include "src/chatList/uistate/ChatListUIState.h"
#include "src/chatList/viewmodel/ChatListViewModel.h"
#include "src/messageList/uistate/MessageListUIState.h"
#include "src/messageList/viewmodel/MessageListViewModel.h"
#include "src/sdk/IMSDKManager.h"
#include "src/sdk/IMThreadPoolManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // ========== 初始化全局线程池（单例）==========
    IMThreadPoolManager::instance().initialize();

    // ========== 创建 SDK Manager（纯 C++ Wrapper，使用 shared_ptr 管理）==========
    auto sdkManager = std::make_shared<IMSDKManager>();
    sdkManager->initialize();

    QQmlApplicationEngine engine;
    
    // ========== 创建 UIState ==========
    auto chatListUIState = std::make_unique<ChatListUIState>(&app);
    auto messageListUIState = std::make_unique<MessageListUIState>(&app);
    
    // ========== 创建 ViewModel（注入 SDKManager）==========
    // ChatListViewModel 会：
    // 1. 注入事件回调到 SDKManager（持续事件流）
    //    - setMessageReceivedCallback() → 更新会话列表预览
    // 2. 使用协程调用 SDK API（请求-响应）
    //    - co_await login() → 返回 LoginResult
    //    - co_await fetchConversations() → 返回 QStringList
    auto chatListViewModel = std::make_unique<ChatListViewModel>(
        chatListUIState.get(), 
        sdkManager,  // ⚠️ 传递 shared_ptr，ViewModel 会存储为 weak_ptr
        &app
    );
    
    // MessageListViewModel 会：
    // 1. 接收来自 ChatListViewModel 的消息通知
    // 2. 使用协程调用 SDK API（请求-响应）
    //    - co_await sendMessage() → 返回 SendMessageResult
    //    - co_await enterChat() → 拉取历史消息
    auto messageListViewModel = std::make_unique<MessageListViewModel>(
        messageListUIState.get(), 
        chatListUIState.get(),
        sdkManager,  // ⚠️ 传递 shared_ptr，ViewModel 会存储为 weak_ptr
        &app
    );
    
    // ========== 连接两个 ViewModel（消息分发）==========
    // ChatListViewModel 统一接收 SDK 消息，然后分发给 MessageListViewModel
    chatListViewModel->set_message_list_view_model(messageListViewModel.get());
    
    // ========== 注册到 QML（仅供UI使用）==========
    // 注意：sdkManager 不再是 QObject，QML 无法直接调用协程方法
    // 所有 SDK 操作都通过 ViewModel 中转
    engine.rootContext()->setContextProperty("chatListUIState", chatListUIState.get());
    engine.rootContext()->setContextProperty("messageListUIState", messageListUIState.get());
    
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("ROCIM", "Main");

    int result = app.exec();
    
    // ========== 应用退出时清理全局线程池 ==========
    IMThreadPoolManager::instance().cleanup();
    
    return result;
}
