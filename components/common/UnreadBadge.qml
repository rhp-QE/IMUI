import QtQuick

// 未读消息数气泡组件
Rectangle {
    id: root
    
    // 对外暴露属性
    property int count: 0
    
    width: 20
    height: 20
    radius: 10
    color: "#FF3B30"
    
    Text {
        anchors.centerIn: parent
        text: root.count > 99 ? "99+" : root.count.toString()
        font.pixelSize: 11
        font.bold: true
        color: "white"
    }
}

