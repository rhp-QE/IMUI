#ifndef MESSAGEUISTATE_H
#define MESSAGEUISTATE_H

#include <QObject>
#include <QString>

// 单条消息的 UIState
class MessageUIState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString messageId READ messageId CONSTANT)
    Q_PROPERTY(QString senderId READ senderId CONSTANT)
    Q_PROPERTY(QString senderName READ senderName CONSTANT)
    Q_PROPERTY(QString content READ content CONSTANT)
    Q_PROPERTY(QString timestamp READ timestamp CONSTANT)
    Q_PROPERTY(bool isSelf READ isSelf CONSTANT)
    Q_PROPERTY(int messageType READ messageType CONSTANT)  // 0=文本，1=图片，2=系统消息

public:
    explicit MessageUIState(QObject *parent = nullptr)
        : QObject(parent), m_isSelf(false), m_messageType(0), m_orderIndex(0) {}

    MessageUIState(const QString &messageId,
                   const QString &senderId,
                   const QString &senderName,
                   const QString &content,
                   const QString &timestamp,
                   bool isSelf = false,
                   int messageType = 0,
                   qint64 orderIndex = 0,
                   QObject *parent = nullptr)
        : QObject(parent)
        , m_messageId(messageId)
        , m_senderId(senderId)
        , m_senderName(senderName)
        , m_content(content)
        , m_timestamp(timestamp)
        , m_isSelf(isSelf)
        , m_messageType(messageType)
        , m_orderIndex(orderIndex)
    {}

    QString messageId() const { return m_messageId; }
    QString senderId() const { return m_senderId; }
    QString senderName() const { return m_senderName; }
    QString content() const { return m_content; }
    QString timestamp() const { return m_timestamp; }
    bool isSelf() const { return m_isSelf; }
    int messageType() const { return m_messageType; }
    qint64 orderIndex() const { return m_orderIndex; }

private:
    QString m_messageId;
    QString m_senderId;
    QString m_senderName;
    QString m_content;
    QString m_timestamp;
    bool m_isSelf;
    int m_messageType;
    qint64 m_orderIndex;  // client_order_index 用于排序
};

#endif // MESSAGEUISTATE_H
