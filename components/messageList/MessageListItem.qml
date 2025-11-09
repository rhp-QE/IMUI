import QtQuick
import QtQuick.Controls

// 消息列表项组件（聊天气泡）
Item {
    id: root
    
    required property var modelData
    required property int index
    
    width: ListView.view ? ListView.view.width : parent.width
    height: Math.max(contentText.implicitHeight + 30, 60)
    
    // 头像
    Rectangle {
        id: avatar
        x: root.modelData.isSelf ? parent.width - 36 - 12 : 12
        y: 10
        width: 36
        height: 36
        radius: 8
        color: "#007AFF"
        
        Text {
            anchors.centerIn: parent
            text: root.modelData.senderName.substring(0, 1)
            font.pixelSize: 14
            font.bold: true
            color: "white"
        }
    }
    
    // 消息气泡
    Rectangle {
        id: messageContent
        
        x: root.modelData.isSelf ? avatar.x - width - 8 : avatar.x + avatar.width + 8
        y: 10
        width: Math.min(contentText.implicitWidth + 24, parent.width - 72)
        height: contentText.implicitHeight + 20
        radius: 8
        color: root.modelData.isSelf ? "#95D4FC" : "#FFFFFF"
        border.width: root.modelData.isSelf ? 0 : 1
        border.color: "#E5E5E5"
        
        Text {
            id: contentText
            x: 12
            y: 10
            text: root.modelData.content
            font.pixelSize: 14
            color: "#000000"
            wrapMode: Text.Wrap
            width: Math.min(implicitWidth, root.width - 72 - 24)
        }
    }
}

