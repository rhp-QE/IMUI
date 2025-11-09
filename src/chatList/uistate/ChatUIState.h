#ifndef CHATUISTATE_H
#define CHATUISTATE_H

#include <QObject>
#include <QString>

// 单个会话的 UIState
class ChatUIState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString chatId READ chatId CONSTANT)
    Q_PROPERTY(QString chatName READ chatName CONSTANT)
    Q_PROPERTY(QString chatAvatar READ chatAvatar CONSTANT)
    Q_PROPERTY(QString lastMessage READ lastMessage NOTIFY lastMessageChanged)
    Q_PROPERTY(QString timestamp READ timestamp NOTIFY timestampChanged)
    Q_PROPERTY(qint64 last_message_time READ last_message_time NOTIFY last_message_time_changed)  // 真实时间戳（用于排序）
    Q_PROPERTY(int unreadCount READ unreadCount NOTIFY unreadCountChanged)
    Q_PROPERTY(bool isOnline READ isOnline NOTIFY isOnlineChanged)

public:
    explicit ChatUIState(QObject *parent = nullptr)
        : QObject(parent), m_unreadCount(0), m_isOnline(false), m_last_message_time(0) {}

    ChatUIState(const QString &chatId,
                const QString &chatName,
                const QString &chatAvatar,
                const QString &lastMessage,
                const QString &timestamp,
                qint64 last_message_time = 0,
                int unreadCount = 0,
                bool isOnline = false,
                QObject *parent = nullptr)
        : QObject(parent)
        , m_chatId(chatId)
        , m_chatName(chatName)
        , m_chatAvatar(chatAvatar)
        , m_lastMessage(lastMessage)
        , m_timestamp(timestamp)
        , m_last_message_time(last_message_time)
        , m_unreadCount(unreadCount)
        , m_isOnline(isOnline)
    {}

    QString chatId() const { return m_chatId; }
    QString chatName() const { return m_chatName; }
    QString chatAvatar() const { return m_chatAvatar; }
    QString lastMessage() const { return m_lastMessage; }
    QString timestamp() const { return m_timestamp; }
    qint64 last_message_time() const { return m_last_message_time; }
    int unreadCount() const { return m_unreadCount; }
    bool isOnline() const { return m_isOnline; }

    void setLastMessage(const QString &message) {
        if (m_lastMessage != message) {
            m_lastMessage = message;
            emit lastMessageChanged();
        }
    }

    void setTimestamp(const QString &timestamp) {
        if (m_timestamp != timestamp) {
            m_timestamp = timestamp;
            emit timestampChanged();
        }
    }
    
    void set_last_message_time(qint64 time) {
        if (m_last_message_time != time) {
            m_last_message_time = time;
            emit last_message_time_changed();
        }
    }

    void setUnreadCount(int count) {
        if (m_unreadCount != count) {
            m_unreadCount = count;
            emit unreadCountChanged();
        }
    }

    void setIsOnline(bool online) {
        if (m_isOnline != online) {
            m_isOnline = online;
            emit isOnlineChanged();
        }
    }

signals:
    void lastMessageChanged();
    void timestampChanged();
    void last_message_time_changed();
    void unreadCountChanged();
    void isOnlineChanged();

private:
    QString m_chatId;
    QString m_chatName;
    QString m_chatAvatar;
    QString m_lastMessage;
    QString m_timestamp;
    qint64 m_last_message_time;  // Unix 时间戳（毫秒），用于排序
    int m_unreadCount;
    bool m_isOnline;
};

#endif // CHATUISTATE_H

