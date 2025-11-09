#include "ChatListUIState.h"
#include <algorithm>

ChatListUIState::ChatListUIState(QObject *parent)
    : QObject(parent)
{
}

QQmlListProperty<ChatUIState> ChatListUIState::chats()
{
    return QQmlListProperty<ChatUIState>(this, this,
                                          &ChatListUIState::chatsCount,
                                          &ChatListUIState::chatsAt);
}

void ChatListUIState::addChat(const QString &chatId,
                               const QString &chatName,
                               const QString &chatAvatar,
                               const QString &lastMessage)
{
    if (m_add_chat_func) {
        m_add_chat_func(chatId, chatName, chatAvatar, lastMessage);
    }
}

void ChatListUIState::deleteChat(int index)
{
    if (m_delete_chat_func) {
        m_delete_chat_func(index);
    }
}

void ChatListUIState::onChatClicked(int index)
{
    if (m_chat_clicked_func) {
        m_chat_clicked_func(index);
    }
}

void ChatListUIState::login(const QString &userId,
                            const QString &appId,
                            const QString &deviceId,
                            const QString &token)
{
    if (m_login_func) {
        m_login_func(userId, appId, deviceId, token);
    }
}

ChatUIState* ChatListUIState::getChatAt(int index) const
{
    if (index >= 0 && index < m_chats.count()) {
        return m_chats.at(index);
    }
    return nullptr;
}

void ChatListUIState::appendChat(ChatUIState *chat)
{
    m_chats.append(chat);
    
    // ⚠️ 批量更新时不触发信号
    if (!m_is_updating) {
        emit chatsChanged();
        emit chatCountChanged();
    }
}

void ChatListUIState::insertChat(int index, ChatUIState *chat)
{
    m_chats.insert(index, chat);
    emit chatsChanged();
    emit chatCountChanged();
}

void ChatListUIState::removeChat(int index)
{
    if (index >= 0 && index < m_chats.count()) {
        ChatUIState *chat = m_chats.takeAt(index);
        chat->deleteLater();
        emit chatsChanged();
        emit chatCountChanged();
    }
}

void ChatListUIState::moveChat(int fromIndex, int toIndex)
{
    if (fromIndex >= 0 && fromIndex < m_chats.count() &&
        toIndex >= 0 && toIndex <= m_chats.count() &&
        fromIndex != toIndex) {
        m_chats.move(fromIndex, toIndex);
        emit chatsChanged();
    }
}

void ChatListUIState::clearChats()
{
    // ⚠️ 关键：先清空列表引用并通知 QML，再删除对象
    // 避免 QML 在删除过程中访问对象导致崩溃
    
    if (m_chats.isEmpty()) {
        return;
    }
    
    QList<ChatUIState*> oldChats = m_chats;
    m_chats.clear();
    emit chatsChanged();
    emit chatCountChanged();
    
    // 使用 deleteLater 让 Qt 在安全时机删除
    for (auto *chat : oldChats) {
        if (chat) {
            chat->deleteLater();
        }
    }
}

ChatUIState* ChatListUIState::findChatById(const QString &chatId, int &outIndex) const
{
    for (int i = 0; i < m_chats.count(); ++i) {
        if (m_chats[i]->chatId() == chatId) {
            outIndex = i;
            return m_chats[i];
        }
    }
    outIndex = -1;
    return nullptr;
}

void ChatListUIState::setCurrentChatId(const QString &chatId)
{
    if (m_currentChatId != chatId) {
        m_currentChatId = chatId;
        emit currentChatIdChanged();
    }
}

qsizetype ChatListUIState::chatsCount(QQmlListProperty<ChatUIState> *property)
{
    ChatListUIState *uiState = qobject_cast<ChatListUIState*>(property->object);
    return uiState ? uiState->m_chats.count() : 0;
}

ChatUIState* ChatListUIState::chatsAt(QQmlListProperty<ChatUIState> *property, qsizetype index)
{
    ChatListUIState *uiState = qobject_cast<ChatListUIState*>(property->object);
    if (uiState && index >= 0 && index < uiState->m_chats.count()) {
        return uiState->m_chats.at(index);
    }
    return nullptr;
}

void ChatListUIState::begin_update()
{
    // ⚠️ 开始批量更新，暂停信号发送
    m_is_updating = true;
}

void ChatListUIState::end_update()
{
    // ⚠️ 结束批量更新，触发一次信号刷新 UI
    m_is_updating = false;
    emit chatsChanged();
    emit chatCountChanged();
}

void ChatListUIState::sort_chats_internal()
{
    // ⚠️ 内部排序，不触发信号（类似 UITableView reloadData 前的数据准备）
    // 按 last_message_time 降序排序
    std::sort(m_chats.begin(), m_chats.end(), [](ChatUIState* a, ChatUIState* b) {
        return a->last_message_time() > b->last_message_time();
    });
}

