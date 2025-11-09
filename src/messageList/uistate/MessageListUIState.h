#ifndef MESSAGELISTUISTATE_H
#define MESSAGELISTUISTATE_H

#include <QObject>
#include <QQmlListProperty>
#include <functional>
#include "MessageUIState.h"

// 消息列表的 UIState
class MessageListUIState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QQmlListProperty<MessageUIState> messages READ messages NOTIFY messagesChanged)
    Q_PROPERTY(int messageCount READ messageCount NOTIFY messageCountChanged)
    Q_PROPERTY(QString chatId READ chatId WRITE setChatId NOTIFY chatIdChanged)
    Q_PROPERTY(QString chatName READ chatName WRITE setChatName NOTIFY chatNameChanged)
    Q_PROPERTY(bool isOnline READ isOnline WRITE setIsOnline NOTIFY isOnlineChanged)

public:
    explicit MessageListUIState(QObject *parent = nullptr);

    QQmlListProperty<MessageUIState> messages();
    int messageCount() const { return m_messages.count(); }
    QString chatId() const { return m_chatId; }
    QString chatName() const { return m_chatName; }
    bool isOnline() const { return m_isOnline; }

    void setChatId(const QString &id);
    void setChatName(const QString &name);
    void setIsOnline(bool online);

    // UI 调用的方法
    Q_INVOKABLE void sendMessage(const QString &content);
    Q_INVOKABLE void loadMessages(const QString &chatId);

    // 依赖注入接口
    using SendMessageFunc = std::function<void(const QString&)>;
    using LoadMessagesFunc = std::function<void(const QString&)>;

    void inject_send_message(SendMessageFunc func) { m_send_message_func = func; }
    void inject_load_messages(LoadMessagesFunc func) { m_load_messages_func = func; }

    // ViewModel 更新数据的接口
    void appendMessage(MessageUIState *message);
    void insertMessageSorted(MessageUIState *message);  // 按 orderIndex 插入
    void clearMessages();

signals:
    void messagesChanged();
    void messageCountChanged();
    void chatIdChanged();
    void chatNameChanged();
    void isOnlineChanged();

private:
    QList<MessageUIState*> m_messages;
    QString m_chatId;
    QString m_chatName;
    bool m_isOnline = false;

    SendMessageFunc m_send_message_func;
    LoadMessagesFunc m_load_messages_func;

    static qsizetype messagesCount(QQmlListProperty<MessageUIState> *property);
    static MessageUIState* messagesAt(QQmlListProperty<MessageUIState> *property, qsizetype index);
};

#endif // MESSAGELISTUISTATE_H

