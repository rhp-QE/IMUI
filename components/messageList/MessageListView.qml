import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// 右侧消息列表视图
Item {
    id: root
    
    // 发送消息函数
    function sendMessage() {
        if (inputField.text.trim() !== "") {
            messageListUIState.sendMessage(inputField.text)
            inputField.text = ""
            inputField.focus = true
        }
    }
    
    ColumnLayout {
        anchors.fill: parent
        anchors.topMargin: 0  // 顶部紧贴titleBar
        anchors.leftMargin: 0
        anchors.rightMargin: 0
        anchors.bottomMargin: 12  // 底部留白，让圆角露出来
        spacing: 0
        
        // 顶部标题栏
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 40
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
            
            // 底部分隔线
            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.right: parent.right
                anchors.rightMargin: 20
                height: 1
                color: "#E5E5E5"
            }
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 20
                anchors.rightMargin: 20
                spacing: 10
                
                Text {
                    text: messageListUIState.chatName
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                    color: "#000000"
                }
                
                // 在线状态
                Rectangle {
                    visible: messageListUIState.isOnline
                    width: 8
                    height: 8
                    radius: 4
                    color: "#12B312"
                }
                
                Item { Layout.fillWidth: true }
                
                // 功能按钮
                Row {
                    spacing: 15
                    
                    Repeater {
                        model: ["📞", "📹", "📄", "👥", "⋯"]
                        
                        Text {
                            text: modelData
                            font.pixelSize: 18
                            color: "#666666"
                        }
                    }
                }
            }
        }
        
        // 消息列表
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#FFFFFF"  // 确保消息列表区域是白色
            
            ListView {
                id: messageListView
                anchors.fill: parent
                clip: true  // 防止消息溢出到标题栏
                
                model: messageListUIState.messages
                
                // 性能优化
                reuseItems: true
                cacheBuffer: 200
                
                // 禁用弹跳效果
                boundsBehavior: Flickable.StopAtBounds
                
                // 显示滚动条
                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AsNeeded
                    width: 8
                }
                
                delegate: MessageListItem {
                }
                
                // 自动滚动到底部（最新消息）
                onCountChanged: {
                    Qt.callLater(function() {
                        positionViewAtEnd()
                    })
                }
                
                Component.onCompleted: {
                    positionViewAtEnd()
                }
                
                // 空状态
                Rectangle {
                    anchors.fill: parent
                    visible: messageListView.count === 0
                    color: "transparent"
                    
                    Text {
                        anchors.centerIn: parent
                        text: "暂无消息"
                        font.pixelSize: 14
                        color: "#999999"
                    }
                }
            }
        }
        
        // 底部输入栏
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 160
            color: "#FFFFFF"
            radius: 12
            
            // 遮住上半部分的圆角
            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 12
                color: "#FFFFFF"
            }
            
            // 顶部分隔线
            Rectangle {
                anchors.top: parent.top
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: "#E5E5E5"
            }
            
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                
                // 工具栏
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 40
                    color: "transparent"
                    
                    Row {
                        anchors.left: parent.left
                        anchors.leftMargin: 12
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 15
                        
                        Repeater {
                            model: ["😀", "✂️", "📁", "🖼️", "🎤"]
                            
                            Text {
                                text: modelData
                                font.pixelSize: 18
                            }
                        }
                    }
                }
                
                // 输入框
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "transparent"
                    
                    ScrollView {
                        anchors.fill: parent
                        anchors.margins: 12
                        
                        TextArea {
                            id: inputField
                            placeholderText: "请输入消息..."
                            font.pixelSize: 14
                            wrapMode: TextArea.Wrap
                            
                            // 回车发送消息
                            Keys.onReturnPressed: function(event) {
                                if (event.modifiers === Qt.NoModifier) {
                                    root.sendMessage()
                                    event.accepted = true
                                }
                            }
                        }
                    }
                }
                
                // 发送按钮
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 40
                    color: "transparent"
                    
                    Rectangle {
                        anchors.right: parent.right
                        anchors.rightMargin: 12
                        anchors.verticalCenter: parent.verticalCenter
                        width: 70
                        height: 28
                        radius: 4
                        color: inputField.text.trim() !== "" ? "#1296DB" : "#D6D6D6"
                        
                        Text {
                            anchors.centerIn: parent
                            text: "发送"
                            font.pixelSize: 13
                            color: "white"
                        }
                        
                        MouseArea {
                            anchors.fill: parent
                            enabled: inputField.text.trim() !== ""
                            cursorShape: enabled ? Qt.PointingHandCursor : Qt.ArrowCursor
                            onClicked: root.sendMessage()
                        }
                    }
                }
            }
        }
    }
}

