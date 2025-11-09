import QtQuick

// 头像组件
Rectangle {
    id: root
    
    // 对外暴露属性
    property string senderName: ""
    property bool isOnline: false
    property color avatarColor: "#007AFF"
    
    radius: 8
    color: avatarColor
    
    // 在线状态指示器
    Rectangle {
        visible: root.isOnline
        width: 14
        height: 14
        radius: 7
        color: "#4CD964"
        border.color: "white"
        border.width: 2
        anchors.right: parent.right
        anchors.bottom: parent.bottom
    }
    
    // 显示姓名首字母
    Text {
        anchors.centerIn: parent
        text: root.senderName.length > 0 ? root.senderName.substring(0, 1) : "?"
        font.pixelSize: 20
        font.bold: true
        color: "white"
    }
}

