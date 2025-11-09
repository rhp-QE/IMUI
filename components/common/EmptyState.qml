import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 空状态提示组件
Rectangle {
    id: root
    
    // 对外暴露属性
    property string icon: "📭"
    property string message: "暂无消息"
    
    color: "white"
    
    ColumnLayout {
        anchors.centerIn: parent
        spacing: 16
        
        Text {
            text: root.icon
            font.pixelSize: 64
            Layout.alignment: Qt.AlignHCenter
        }
        
        Text {
            text: root.message
            font.pixelSize: 16
            color: "#999999"
            Layout.alignment: Qt.AlignHCenter
        }
    }
}

