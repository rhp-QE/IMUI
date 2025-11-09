#ifndef CHATLISTUISTATE_H
#define CHATLISTUISTATE_H

#include <QObject>
#include <QQmlListProperty>
#include <functional>
#include "ChatUIState.h"

// 会话列表的 UIState
class ChatListUIState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QQmlListProperty<ChatUIState> chats READ chats NOTIFY chatsChanged)
    Q_PROPERTY(int chatCount READ chatCount NOTIFY chatCountChanged)
    Q_PROPERTY(QString currentChatId READ currentChatId NOTIFY currentChatIdChanged)

public:
    explicit ChatListUIState(QObject *parent = nullptr);

    QQmlListProperty<ChatUIState> chats();
    int chatCount() const { return m_chats.count(); }
    QString currentChatId() const { return m_currentChatId; }

    // UI 调用的方法
    Q_INVOKABLE void addChat(const QString &chatId,
                             const QString &chatName,
                             const QString &chatAvatar,
                             const QString &lastMessage);
    
    Q_INVOKABLE void deleteChat(int index);
    Q_INVOKABLE void onChatClicked(int index);
    Q_INVOKABLE ChatUIState* getChatAt(int index) const;
    
    // 登录方法
    Q_INVOKABLE void login(const QString &userId,
                          const QString &appId,
                          const QString &deviceId,
                          const QString &token);

    // 依赖注入接口
    using AddChatFunc = std::function<void(const QString&, const QString&, const QString&, const QString&)>;
    using DeleteChatFunc = std::function<void(int)>;
    using ChatClickedFunc = std::function<void(int)>;
    using LoginFunc = std::function<void(const QString&, const QString&, const QString&, const QString&)>;

    void inject_add_chat(AddChatFunc func) { m_add_chat_func = func; }
    void inject_delete_chat(DeleteChatFunc func) { m_delete_chat_func = func; }
    void inject_chat_clicked(ChatClickedFunc func) { m_chat_clicked_func = func; }
    void inject_login(LoginFunc func) { m_login_func = func; }

    // ViewModel 更新数据的接口
    void appendChat(ChatUIState *chat);
    void insertChat(int index, ChatUIState *chat);
    void removeChat(int index);
    void moveChat(int fromIndex, int toIndex);
    void clearChats();
    ChatUIState* findChatById(const QString &chatId, int &outIndex) const;
    void setCurrentChatId(const QString &chatId);
    
    // ⚠️ 批量更新接口（参考 UITableView reloadData）
    void begin_update();  // 开始批量更新
    void end_update();    // 结束批量更新，触发一次信号
    void sort_chats_internal();  // 内部排序，不触发信号

signals:
    void chatsChanged();
    void chatCountChanged();
    void currentChatIdChanged();
    void loginSuccess();
    void loginFailed(const QString &error);

private:
    QList<ChatUIState*> m_chats;
    QString m_currentChatId;
    bool m_is_updating = false;  // ⚠️ 批量更新标志

    AddChatFunc m_add_chat_func;
    DeleteChatFunc m_delete_chat_func;
    ChatClickedFunc m_chat_clicked_func;
    LoginFunc m_login_func;

    static qsizetype chatsCount(QQmlListProperty<ChatUIState> *property);
    static ChatUIState* chatsAt(QQmlListProperty<ChatUIState> *property, qsizetype index);
};

#endif // CHATLISTUISTATE_H

