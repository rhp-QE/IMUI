import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 搜索栏组件
Rectangle {
    id: root
    
    width: parent.width
    height: 48
    color: "#FFFFFF"
    radius: 12  // 顶部圆角
    
    // 遮住底部圆角
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 12
        color: "#FFFFFF"
    }
    
    // 对外暴露属性
    property alias searchText: searchField.text
    
    RowLayout {
        anchors.centerIn: parent
        width: parent.width - 24
        spacing: 8
        
        // 搜索输入框
        Rectangle {
            Layout.fillWidth: true
            height: 32
            radius: 8
            color: "#ECECEC"  // 与窗口背景一致
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 10
                anchors.rightMargin: 10
                spacing: 6
                
                Text {
                    text: "🔍"
                    font.pixelSize: 14
                    color: "#999999"
                }
                
                TextField {
                    id: searchField
                    Layout.fillWidth: true
                    placeholderText: "搜索"
                    placeholderTextColor: "#C0C0C0"
                    font.pixelSize: 13
                    color: "#000000"
                    leftPadding: 0
                    rightPadding: 0
                    topPadding: 0
                    bottomPadding: 0
                    background: Item {}
                }
            }
        }
        
        // 右侧加号按钮
        Rectangle {
            width: 32
            height: 32
            radius: 8
            color: "#ECECEC"  // 浅灰色背景，与搜索输入框一致
            
            Text {
                anchors.centerIn: parent
                text: "+"
                font.pixelSize: 20
                color: "#000000"
            }
            
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    // 添加联系人或群组
                }
            }
        }
    }
}

