#ifndef CHATLISTVIEWMODEL_H
#define CHATLISTVIEWMODEL_H

#include <QObject>
#include <memory>
#include "../uistate/ChatListUIState.h"
#include "../uistate/ChatUIState.h"

// 前向声明
class IMSDKManager;

// 前向声明
class MessageListViewModel;

// 会话列表 ViewModel
class ChatListViewModel : public QObject
{
    Q_OBJECT

public:
    explicit ChatListViewModel(ChatListUIState *uiState, 
                              std::shared_ptr<IMSDKManager> sdkManager,
                              QObject *parent = nullptr);
    
    // 设置 MessageListViewModel（用于消息分发）
    void set_message_list_view_model(MessageListViewModel* messageListViewModel);

private:
    void handleAddChat(const QString &chatId,
                      const QString &chatName,
                      const QString &chatAvatar,
                      const QString &lastMessage);
    
    void handleDeleteChat(int index);
    void handleChatClicked(int index);
    void handle_login(const QString &userId,
                     const QString &appId,
                     const QString &deviceId,
                     const QString &token);

    QString getCurrentTimestamp() const;
    ChatUIState* findChatById(const QString &chatId, int &outIndex);
    QString extract_other_user_id_from_conv(const QString& conversation_id) const;
    
    // SDK 回调处理
    void onConversationsFetched(const QStringList& conversationIds);
    void onLoginSuccess();

private:
    ChatListUIState *m_uiState;
    std::weak_ptr<IMSDKManager> m_sdk_manager;  // ⚠️ 弱指针，避免循环引用
    MessageListViewModel *m_messageListViewModel = nullptr;  // 用于消息分发
};

#endif // CHATLISTVIEWMODEL_H
