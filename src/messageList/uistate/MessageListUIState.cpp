#include "MessageListUIState.h"

MessageListUIState::MessageListUIState(QObject *parent)
    : QObject(parent)
    , m_isOnline(false)
{
}

QQmlListProperty<MessageUIState> MessageListUIState::messages()
{
    return QQmlListProperty<MessageUIState>(this, this,
                                             &MessageListUIState::messagesCount,
                                             &MessageListUIState::messagesAt);
}

void MessageListUIState::setChatId(const QString &id)
{
    if (m_chatId != id) {
        m_chatId = id;
        emit chatIdChanged();
    }
}

void MessageListUIState::setChatName(const QString &name)
{
    if (m_chatName != name) {
        m_chatName = name;
        emit chatNameChanged();
    }
}

void MessageListUIState::setIsOnline(bool online)
{
    if (m_isOnline != online) {
        m_isOnline = online;
        emit isOnlineChanged();
    }
}

void MessageListUIState::sendMessage(const QString &content)
{
    if (m_send_message_func) {
        m_send_message_func(content);
    }
}

void MessageListUIState::loadMessages(const QString &chatId)
{
    if (m_load_messages_func) {
        m_load_messages_func(chatId);
    }
}

void MessageListUIState::appendMessage(MessageUIState *message)
{
    m_messages.append(message);
    emit messagesChanged();
    emit messageCountChanged();
}

void MessageListUIState::insertMessageSorted(MessageUIState *message)
{
    if (!message) {
        qWarning() << "Attempting to insert null message";
        return;
    }
    
    // 按 orderIndex 插入（升序：orderIndex 越小越靠前，越大越靠后）
    int insertPos = 0;
    for (int i = 0; i < m_messages.count(); ++i) {
        // ⚠️ 关键：检查指针有效性，避免访问已删除的对象
        if (!m_messages[i]) {
            qWarning() << "Found null message at index" << i;
            continue;
        }
        
        if (m_messages[i]->orderIndex() > message->orderIndex()) {
            break;
        }
        insertPos = i + 1;
    }
    
    m_messages.insert(insertPos, message);
    emit messagesChanged();
    emit messageCountChanged();
}

void MessageListUIState::clearMessages()
{
    // ⚠️ 关键：先发出信号让 QML 解绑，再删除对象
    // 这样避免 QML 在对象被删除时还在访问
    
    if (m_messages.isEmpty()) {
        return;  // 已经是空的，无需清空
    }
    
    // 先清空列表引用，触发 QML 更新
    QList<MessageUIState*> oldMessages = m_messages;
    m_messages.clear();
    emit messagesChanged();
    emit messageCountChanged();
    
    // 然后删除旧对象（使用 deleteLater 让 Qt 在安全时机删除）
    for (auto *msg : oldMessages) {
        if (msg) {
            msg->deleteLater();
        }
    }
}

qsizetype MessageListUIState::messagesCount(QQmlListProperty<MessageUIState> *property)
{
    MessageListUIState *uiState = qobject_cast<MessageListUIState*>(property->object);
    return uiState ? uiState->m_messages.count() : 0;
}

MessageUIState* MessageListUIState::messagesAt(QQmlListProperty<MessageUIState> *property, qsizetype index)
{
    MessageListUIState *uiState = qobject_cast<MessageListUIState*>(property->object);
    if (uiState && index >= 0 && index < uiState->m_messages.count()) {
        return uiState->m_messages.at(index);
    }
    return nullptr;
}

