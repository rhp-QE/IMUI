import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 会话列表项组件
Item {
    id: root
    
    required property var modelData
    required property int index
    required property string currentChatId
    
    signal clicked(int clickedIndex)
    
    width: ListView.view ? ListView.view.width : parent.width
    height: 68
    
    // 背景（选中状态）
    Rectangle {
        anchors.fill: parent
        radius: 0  // 列表项不需要圆角
        color: root.modelData.chatId === root.currentChatId ? 
               "#e6f0f5" : (mouseArea.pressed ? "#F5F5F5" : "#FFFFFF")  // 浅雾蓝，清爽冷色调
        
        MouseArea {
            id: mouseArea
            anchors.fill: parent
            onClicked: root.clicked(root.index)
        }
    }
    
    // Flex布局
    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        anchors.topMargin: 10
        anchors.bottomMargin: 10
        spacing: 10
        
        // 头像
        Item {
            Layout.preferredWidth: 36
            Layout.preferredHeight: 36
            Layout.alignment: Qt.AlignVCenter
            
            Rectangle {
                anchors.fill: parent
                radius: 8
                color: "#007AFF"
                
                Rectangle {
                    visible: root.modelData.isOnline
                    width: 10
                    height: 10
                    radius: 5
                    color: "#12B312"
                    border.color: "white"
                    border.width: 1.5
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                }
                
                Text {
                    anchors.centerIn: parent
                    text: root.modelData.chatName.substring(0, 1)
                    font.pixelSize: 14
                    font.bold: true
                    color: "white"
                }
            }
        }
        
        // 消息内容
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.alignment: Qt.AlignVCenter
            spacing: 6
            
            // 用户名 + 时间
            RowLayout {
                Layout.fillWidth: true
                spacing: 6
                
                Text {
                    text: root.modelData.chatName
                    font.pixelSize: 16
                    font.weight: Font.Medium
                    color: "#000000"
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                }
                
                Text {
                    text: root.modelData.timestamp
                    font.pixelSize: 11
                    color: "#999999"
                }
            }
            
            // 消息预览 + 未读气泡
            RowLayout {
                Layout.fillWidth: true
                spacing: 6
                
                Text {
                    text: root.modelData.lastMessage
                    font.pixelSize: 13
                    color: "#999999"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
                
                Rectangle {
                    visible: root.modelData.unreadCount > 0
                    implicitWidth: root.modelData.unreadCount > 99 ? 22 : 18
                    implicitHeight: 18
                    radius: 9
                    color: "#FA5151"
                    
                    Text {
                        anchors.centerIn: parent
                        text: root.modelData.unreadCount > 99 ? "99+" : root.modelData.unreadCount.toString()
                        font.pixelSize: 11
                        color: "white"
                    }
                }
            }
        }
    }
}

