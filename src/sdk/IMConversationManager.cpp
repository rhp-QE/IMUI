#include "IMConversationManager.h"
#include <QDebug>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/use_awaitable.hpp>

#include <imsdk/src/include/IMSDK.h>
#include <imsdk/src/include/model/conversation/ConversationModel.h>

IMConversationManager::IMConversationManager(std::shared_ptr<boost::asio::io_context> net_io_context)
    : m_net_io_context(net_io_context)
{
    qDebug() << "IMConversationManager created";
}

void IMConversationManager::set_sdk(std::weak_ptr<roc::imsdk::IMSDK> sdk)
{
    m_sdk = sdk;
}

std::shared_ptr<roc::imsdk::IMSDK> IMConversationManager::get_sdk() const
{
    auto sdk = m_sdk.lock();
    if (!sdk) {
        qWarning() << "SDK instance is no longer available";
    }
    return sdk;
}

boost::asio::awaitable<QStringList> IMConversationManager::fetch_conversations()
{
    auto sdk = get_sdk();
    if (!sdk || !m_net_io_context) {
        qWarning() << "SDK not available";
        co_return QStringList();
    }

    qDebug() << "Fetching conversations...";

    try {
        auto convs = co_await sdk->convs_when_login();
        
        qDebug() << "convs_when_login() returned, convs ptr:" << (void*)convs.get();
        
        if (!convs) {
            qWarning() << "convs is null!";
            co_return QStringList();
        }
        
        qDebug() << "convs->convs.size():" << convs->convs.size();
        
        QStringList conversation_ids;
        for (const auto& conv : convs->convs) {
            QString conv_id = QString::fromStdString(conv->conversation_id());
            qDebug() << "  - Conversation:" << conv_id;
            conversation_ids.append(conv_id);
        }

        qDebug() << "Fetched" << conversation_ids.size() << "conversations, list:" << conversation_ids;
        co_return conversation_ids;

    } catch (const std::exception& e) {
        qCritical() << "Fetch conversations failed:" << e.what();
        co_return QStringList();
    }
}
