#ifndef MESSAGELISTVIEWMODEL_H
#define MESSAGELISTVIEWMODEL_H

#include <QObject>
#include <memory>
#include "../uistate/MessageListUIState.h"
#include "../../chatList/uistate/ChatListUIState.h"

// 前向声明
class IMSDKManager;

namespace roc::imsdk::model {
    class MessageModel;
    class ConversationModel;
}

// 消息列表 ViewModel
class MessageListViewModel : public QObject
{
    Q_OBJECT

public:
    explicit MessageListViewModel(MessageListUIState *messageUIState,
                                  ChatListUIState *chatUIState,
                                  std::shared_ptr<IMSDKManager> sdkManager,
                                  QObject *parent = nullptr);
    
    // 公开接口：用于接收消息（由 ChatListViewModel 调用，直接传递 MessageModel）
    void onMessageReceived(std::shared_ptr<const roc::imsdk::model::MessageModel> message);
    
    // 设置当前会话（持有 ConversationModel）
    void set_current_conversation(std::shared_ptr<roc::imsdk::model::ConversationModel> conversation);

private:
    void handleSendMessage(const QString &content);
    void handleLoadMessages(const QString &chatId);
    void loadMessagesForChat(const QString &chatId);
    void onMessageSent(const QString& messageId);
    
    // 从会话ID提取对方用户ID
    QString extract_other_user_id(const QString& conversation_id) const;

private:
    MessageListUIState *m_messageUIState;
    ChatListUIState *m_chatUIState;
    std::weak_ptr<IMSDKManager> m_sdk_manager;  // ⚠️ 弱指针，避免循环引用
    std::shared_ptr<roc::imsdk::model::ConversationModel> m_current_conversation;  // ⚠️ 当前会话Model
};

#endif // MESSAGELISTVIEWMODEL_H
