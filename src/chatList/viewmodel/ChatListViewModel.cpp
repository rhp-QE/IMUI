#include "ChatListViewModel.h"
#include "../../messageList/viewmodel/MessageListViewModel.h"
#include <QDateTime>
#include <QMetaObject>
#include <QPointer>
#include <algorithm>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include "../../sdk/IMSDKManager.h"
#include "../../sdk/IMThreadPoolManager.h"
#include "../../sdk/IMSDKTypes.h"
#include <imsdk/src/include/model/message/MessageModel.h>

ChatListViewModel::ChatListViewModel(ChatListUIState *uiState, 
                                     std::shared_ptr<IMSDKManager> sdkManager,
                                     QObject *parent)
    : QObject(parent)
    , m_uiState(uiState)
    , m_sdk_manager(sdkManager)  // 存储为弱指针
{
    // ========== 注入回调到 UIState ==========
    m_uiState->inject_add_chat([this](const QString &id, const QString &name, 
                                    const QString &avatar, const QString &msg) {
        handleAddChat(id, name, avatar, msg);
    });
    
    m_uiState->inject_delete_chat([this](int index) {
        handleDeleteChat(index);
    });
    
    m_uiState->inject_chat_clicked([this](int index) {
        handleChatClicked(index);
    });

    m_uiState->inject_login([this](const QString &userId, const QString &appId,
                                   const QString &deviceId, const QString &token) {
        handle_login(userId, appId, deviceId, token);
    });

    // ========== 注入事件流回调到 SDKManager ==========
    // 收到新消息回调（直接传递 MessageModel 智能指针）
    if (auto sdk_manager = m_sdk_manager.lock()) {
        sdk_manager->set_message_received_callback([this](std::shared_ptr<const roc::imsdk::model::MessageModel> message) {
        if (!message) return;
        
        // 从 MessageModel 提取字段
        QString conversation_id = QString::fromStdString(message->conversation_id());
        QString content = QString::fromStdString(message->content());
        
        qDebug() << "ChatListViewModel: received message, conv_id=" << conversation_id;
        
        // 直接用会话ID查找
        int existingIndex = -1;
        ChatUIState *targetChat = findChatById(conversation_id, existingIndex);
        
        // ⚠️ 参考 UITableView reloadData：批量更新数据 → 一次性刷新 UI
        m_uiState->begin_update();
        
        if (targetChat) {
            // 更新现有会话
            qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
            targetChat->setLastMessage(content);
            targetChat->setTimestamp(getCurrentTimestamp());
            targetChat->set_last_message_time(currentTime);  // ⚠️ 关键：更新真实时间戳用于排序
            
            // 如果不是当前会话，增加未读数
            if (m_uiState->currentChatId() != conversation_id) {
                targetChat->setUnreadCount(targetChat->unreadCount() + 1);
            }
        } else {
            // ⚠️ 关键：会话不存在，创建新会话（从 MessageModel 提取信息）
            qDebug() << "Creating new conversation:" << conversation_id;
            
            QString from_user_id = QString::fromStdString(message->from_user_id());
            QString to_user_id = QString::fromStdString(message->to_user_id());
            qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
            
            // ⚠️ 关键：从会话ID提取对方用户ID显示名称
            QString other_user_id = extract_other_user_id_from_conv(conversation_id);
            if (other_user_id.isEmpty()) {
                // 如果提取失败，判断消息发送者
                auto sdk_manager = m_sdk_manager.lock();
                QString current_user_id = sdk_manager ? sdk_manager->get_current_user_id() : QString();
                other_user_id = (from_user_id == current_user_id) ? to_user_id : from_user_id;
            }
            
            // 创建新会话
            ChatUIState *newChat = new ChatUIState(
                conversation_id,
                other_user_id,  // ⚠️ 显示对方用户ID，不加 "User " 前缀
                "",  // 头像
                content,
                getCurrentTimestamp(),
                currentTime,
                1,  // 未读数
                false,  // 在线状态
                m_uiState
            );
            
            m_uiState->appendChat(newChat);
        }
        
        // 内部排序（不触发信号）
        m_uiState->sort_chats_internal();
        
        // 结束批量更新，触发一次 chatsChanged 信号
        m_uiState->end_update();
        
        // 通知 MessageListViewModel（直接传递智能指针）
        if (m_messageListViewModel) {
            m_messageListViewModel->onMessageReceived(message);
        }
        });
    }
}

void ChatListViewModel::set_message_list_view_model(MessageListViewModel* messageListViewModel)
{
    m_messageListViewModel = messageListViewModel;
}

void ChatListViewModel::handleAddChat(const QString &chatId,
                                      const QString &chatName,
                                      const QString &chatAvatar,
                                      const QString &lastMessage)
{
    int existingIndex = -1;
    ChatUIState *existing = findChatById(chatId, existingIndex);
    
    if (existing) {
        // ⚠️ 参考 UITableView reloadData：批量更新数据 → 一次性刷新 UI
        m_uiState->begin_update();
        
        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
        existing->setLastMessage(lastMessage);
        existing->setTimestamp(getCurrentTimestamp());
        existing->set_last_message_time(currentTime);  // ⚠️ 更新真实时间戳
        existing->setUnreadCount(existing->unreadCount() + 1);
        
        // 内部排序（不触发信号）
        m_uiState->sort_chats_internal();
        
        // 结束批量更新，触发一次信号
        m_uiState->end_update();
    } else {
        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
        ChatUIState *newChat = new ChatUIState(
            chatId, chatName, chatAvatar, lastMessage,
            getCurrentTimestamp(), currentTime, 1, true, m_uiState
        );
        
        m_uiState->insertChat(0, newChat);
    }
}

void ChatListViewModel::handleDeleteChat(int index)
{
    if (index < 0 || index >= m_uiState->chatCount())
        return;
    
    m_uiState->removeChat(index);
}

void ChatListViewModel::handleChatClicked(int index)
{
    ChatUIState *chat = m_uiState->getChatAt(index);
    if (chat) {
        chat->setUnreadCount(0);
        m_uiState->setCurrentChatId(chat->chatId());
    }
}

void ChatListViewModel::handle_login(const QString &userId,
                                     const QString &appId,
                                     const QString &deviceId,
                                     const QString &token)
{
    qDebug() << "ChatListViewModel::handle_login called for user:" << userId;
    
    auto io_context = IMThreadPoolManager::instance().get_net_io_context();
    
    // ⚠️ 关键：捕获 weak_ptr，执行时检查并转为 shared_ptr
    auto sdk_manager_weak = m_sdk_manager;
    QPointer<ChatListViewModel> self(this);
    
    boost::asio::co_spawn(*io_context, 
        [self, userId, appId, deviceId, token, sdk_manager_weak, ui_state = m_uiState]() -> boost::asio::awaitable<void> {
        // ⚠️ 关键：lock() 检查 SDKManager 是否还存活
        auto sdk_manager = sdk_manager_weak.lock();
        if (!sdk_manager) {
            qWarning() << "SDKManager已销毁，取消login操作";
            co_return;
        }
        
        try {
            qDebug() << "Starting login coroutine...";
            auto result = co_await sdk_manager->login(userId, appId, deviceId, token);
            
            if (result.success) {
                qDebug() << "Login successful in ViewModel";
                // 切换到主线程发送信号
                QMetaObject::invokeMethod(ui_state, [ui_state, self]() {
                    emit ui_state->loginSuccess();
                    if (self) {  // 检查 ViewModel 是否还存活
                        self->onLoginSuccess();
                    }
                }, Qt::QueuedConnection);
            } else {
                qWarning() << "Login failed:" << result.error;
                QString error_msg = result.error;
                // 切换到主线程发送信号
                QMetaObject::invokeMethod(ui_state, [ui_state, error_msg]() {
                    emit ui_state->loginFailed(error_msg);
                }, Qt::QueuedConnection);
            }
        } catch (const std::exception& e) {
            qCritical() << "Exception during login:" << e.what();
            QString error_msg = QString::fromStdString(e.what());
            // 切换到主线程发送信号
            QMetaObject::invokeMethod(ui_state, [ui_state, error_msg]() {
                emit ui_state->loginFailed(error_msg);
            }, Qt::QueuedConnection);
        }
        co_return;
    }, boost::asio::detached);
}

ChatUIState* ChatListViewModel::findChatById(const QString &chatId, int &outIndex)
{
    return m_uiState->findChatById(chatId, outIndex);
}

QString ChatListViewModel::extract_other_user_id_from_conv(const QString& conversation_id) const
{
    // ⚠️ 从会话ID提取对方用户ID
    // 会话ID格式：0:1:user1:user2
    
    auto sdk_manager = m_sdk_manager.lock();
    if (!sdk_manager) {
        return QString();
    }
    
    QString current_user_id = sdk_manager->get_current_user_id();
    if (current_user_id.isEmpty()) {
        return QString();
}

    QStringList parts = conversation_id.split(':');
    if (parts.size() < 4) {
        return QString();
    }
    
    QString user1 = parts[2];
    QString user2 = parts[3];
    
    // 返回不是当前用户的那个
    if (user1 == current_user_id) {
        return user2;
    } else if (user2 == current_user_id) {
        return user1;
    }
    
    return user1;  // 默认返回第一个
}

QString ChatListViewModel::getCurrentTimestamp() const
{
    QDateTime now = QDateTime::currentDateTime();
    QDate today = QDate::currentDate();
    
    if (now.date() == today) {
        return now.toString("HH:mm");
    } else if (now.date() == today.addDays(-1)) {
        return "昨天";
    } else if (now.date().daysTo(today) < 7) {
        return now.toString("dddd");
    } else {
        return now.toString("MM/dd");
    }
}


void ChatListViewModel::onConversationsFetched(const QStringList& conversationIds)
{
    qDebug() << "Fetched conversations:" << conversationIds;
    
    // ⚠️ 关键：不直接清空！先检查并更新或添加新的
    // 删除不在新列表中的会话
    for (int i = m_uiState->chatCount() - 1; i >= 0; --i) {
        ChatUIState* chat = m_uiState->getChatAt(i);
        if (!conversationIds.contains(chat->chatId())) {
            m_uiState->removeChat(i);
        }
    }
    
    // 添加或更新会话
    for (const QString& convId : conversationIds) {
        int existingIndex = -1;
        ChatUIState* existingChat = m_uiState->findChatById(convId, existingIndex);
        
        if (!existingChat) {
            // ⚠️ 关键：从会话ID提取对方用户ID
            QString other_user_id = extract_other_user_id_from_conv(convId);
            if (other_user_id.isEmpty()) {
                other_user_id = convId;  // 提取失败就显示会话ID
            }
            
            // 新会话，添加
        m_uiState->addChat(
            convId,
                other_user_id,  // ⚠️ 显示对方用户ID，不加前缀
                "",  // ⚠️ 不使用 qrc 路径，避免文件访问问题
            "加载中..."
        );
        }
        // 已存在的会话保持不变，不更新
    }
    
    // 如果有会话，选中第一个
    if (conversationIds.count() > 0) {
        m_uiState->setCurrentChatId(conversationIds[0]);
    }
}

void ChatListViewModel::onLoginSuccess()
{
    qDebug() << "Login success, fetching conversations...";
    
    // 使用全局 io_context 运行协程拉取会话列表
    auto io_context = IMThreadPoolManager::instance().get_net_io_context();
    
    // ⚠️ 关键：捕获 weak_ptr，执行时检查并转为 shared_ptr
    auto sdk_manager_weak = m_sdk_manager;
    QPointer<ChatListViewModel> self(this);
    
    boost::asio::co_spawn(*io_context, 
        [self, sdk_manager_weak]() -> boost::asio::awaitable<void> {
        // ⚠️ 关键：lock() 检查 SDKManager 是否还存活
        auto sdk_manager = sdk_manager_weak.lock();
        if (!sdk_manager) {
            qWarning() << "SDKManager已销毁，取消fetch_conversations操作";
            co_return;
        }
        
        try {
            auto conversations = co_await sdk_manager->fetch_conversations();
            
            // 切换到主线程更新 UIState
            // QPointer 会在对象销毁时自动变为 nullptr
            if (self) {
                QMetaObject::invokeMethod(self, [self, conversations]() {
                    if (self) {  // 再次检查，确保安全
                        self->onConversationsFetched(conversations);
}
                }, Qt::QueuedConnection);
            }
        } catch (const std::exception& e) {
            qCritical() << "Failed to fetch conversations:" << e.what();
        }
        co_return;
    }, boost::asio::detached);
}
