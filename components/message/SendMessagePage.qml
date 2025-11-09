import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    
    Rectangle {
        anchors.fill: parent
        color: "#F5F5F5"
        
        ColumnLayout {
            anchors.fill: parent
            spacing: 0
            
            // 顶部标题栏
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 60
                color: "white"
                
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 20
                    anchors.rightMargin: 20
                    spacing: 15
                    
                    // 返回按钮
                    Button {
                        Layout.preferredWidth: 80
                        Layout.preferredHeight: 36
                        text: "← 返回"
                        
                        background: Rectangle {
                            color: parent.pressed ? "#E0E0E0" : "transparent"
                            radius: 6
                        }
                        
                        contentItem: Text {
                            text: parent.text
                            font.pixelSize: 14
                            color: "#4A90E2"
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                        
                        onClicked: {
                            stackView.pop()
                        }
                    }
                    
                    Text {
                        text: "发送消息"
                        font.pixelSize: 18
                        font.bold: true
                        color: "#333333"
                        Layout.fillWidth: true
                    }
                }
                
                // 底部分割线
                Rectangle {
                    width: parent.width
                    height: 1
                    color: "#E0E0E0"
                    anchors.bottom: parent.bottom
                }
            }
            
            // 内容区域
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true
                
                Rectangle {
                    width: Math.min(parent.width - 40, 600)
                    height: Math.min(parent.height - 40, 500)
                    anchors.centerIn: parent
                    color: "white"
                    radius: 12
                    
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 30
                        spacing: 25
                        
                        // 接收者 UID 输入
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 10
                            
                            Text {
                                text: "接收者 UID"
                                font.pixelSize: 14
                                font.bold: true
                                color: "#333333"
                            }
                            
                            TextField {
                                id: toUserIdInput
                                Layout.fillWidth: true
                                Layout.preferredHeight: 45
                                placeholderText: "请输入对方的用户 ID"
                                font.pixelSize: 14
                                
                                background: Rectangle {
                                    color: toUserIdInput.activeFocus ? "#F0F8FF" : "#F8F8F8"
                                    border.color: toUserIdInput.activeFocus ? "#4A90E2" : "#E0E0E0"
                                    border.width: 2
                                    radius: 8
                                }
                            }
                        }
                        
                        // 消息内容输入
                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            spacing: 10
                            
                            Text {
                                text: "消息内容"
                                font.pixelSize: 14
                                font.bold: true
                                color: "#333333"
                            }
                            
                            ScrollView {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                
                                TextArea {
                                    id: messageInput
                                    placeholderText: "请输入要发送的消息..."
                                    font.pixelSize: 14
                                    wrapMode: TextArea.Wrap
                                    
                                    background: Rectangle {
                                        color: messageInput.activeFocus ? "#F0F8FF" : "#F8F8F8"
                                        border.color: messageInput.activeFocus ? "#4A90E2" : "#E0E0E0"
                                        border.width: 2
                                        radius: 8
                                    }
                                }
                            }
                        }
                        
                        // 状态提示
                        Text {
                            id: statusText
                            Layout.fillWidth: true
                            Layout.preferredHeight: 25
                            font.pixelSize: 13
                            horizontalAlignment: Text.AlignHCenter
                            visible: text.length > 0
                        }
                        
                        // 发送按钮
                        Button {
                            id: sendButton
                            Layout.fillWidth: true
                            Layout.preferredHeight: 50
                            text: "发送消息"
                            enabled: toUserIdInput.text.length > 0 && messageInput.text.length > 0
                            
                            background: Rectangle {
                                color: sendButton.enabled ? 
                                       (sendButton.pressed ? "#3A7BC8" : "#4A90E2") : 
                                       "#CCCCCC"
                                radius: 10
                            }
                            
                            contentItem: Text {
                                text: sendButton.text
                                font.pixelSize: 16
                                font.bold: true
                                color: "white"
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                            
                            onClicked: {
                                if (toUserIdInput.text.trim().length === 0) {
                                    statusText.text = "请输入接收者 UID"
                                    statusText.color = "#FF6B6B"
                                    return
                                }
                                
                                if (messageInput.text.trim().length === 0) {
                                    statusText.text = "请输入消息内容"
                                    statusText.color = "#FF6B6B"
                                    return
                                }
                                
                                statusText.text = "正在发送..."
                                statusText.color = "#4A90E2"
                                
                                // 调用发送消息（通过 ViewModel）
                                // 注意：这个是测试页面，实际应该使用 messageListUIState.sendMessage()
                                messageListUIState.sendMessage(messageInput.text.trim())
                            }
                        }
                    }
                }
            }
        }
    }
    
    // 消息已通过 messageListUIState 发送
    // 成功后会自动更新到消息列表
    Timer {
        id: messageSentTimer
        interval: 500
        onTriggered: {
            statusText.text = "✅ 消息已发送"
            statusText.color = "#4CAF50"
            clearTimer.start()
        }
    }
    
    Timer {
        id: clearTimer
        interval: 1500
        onTriggered: {
            messageInput.text = ""
            statusText.text = ""
        }
    }
}

