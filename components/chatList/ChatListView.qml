import QtQuick
import QtQuick.Controls
import "../common"

// 左侧会话列表视图
Item {
    id: root
    
    Column {
        anchors.fill: parent
        spacing: 0

        // 搜索栏
        SearchBar {
            width: parent.width
        }

        // 会话列表
        ListView {
            id: chatListView
            width: parent.width
            height: parent.height - 60  // 48（搜索栏）+ 12（底部留白）
            clip: true
            spacing: 0

            model: chatListUIState.chats
            
            reuseItems: true
            cacheBuffer: 204
            highlightMoveDuration: 0
            boundsBehavior: Flickable.StopAtBounds
            
            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
                width: 8
            }
            
            delegate: ChatListItem {
                currentChatId: chatListUIState.currentChatId
                
                onClicked: function(clickedIndex) {
                    chatListUIState.onChatClicked(clickedIndex)
                }
            }

            EmptyState {
                anchors.fill: parent
                visible: chatListView.count === 0
                icon: "📭"
                message: "暂无会话"
            }
        }
        
        // 底部留白（让圆角露出来）
        Item {
            width: parent.width
            height: 12
        }
    }
}

