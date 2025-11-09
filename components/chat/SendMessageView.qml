import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    color: "white"
    
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 0
        
        // 标题栏
        Rectangle {
            Layout.fillWidth: true
            height: 50
            color: "white"
            
            RowLayout {
                anchors.fill: parent
                spacing: 12
                
                Rectangle {
                    width: 40
                    height: 40
                    radius: 20
                    color: "#1890ff"
                    
                    Text {
                        anchors.centerIn: parent
                        text: "📤"
                        font.pixelSize: 20
                    }
                }
                
                Text {
                    text: "发送消息"
                    font.pixelSize: 20
                    font.bold: true
                    color: "#262626"
                }
                
                Item {
                    Layout.fillWidth: true
                }
            }
        }
        
        // 分隔线
        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: "#f0f0f0"
            Layout.topMargin: 10
            Layout.bottomMargin: 20
        }
        
        // 表单区域
        ColumnLayout {
            Layout.fillWidth: true
            spacing: 20
            
            // 接收者 UID
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8
                
                Text {
                    text: "接收者 UID *"
                    font.pixelSize: 14
                    font.bold: true
                    color: "#262626"
                }
                
                Rectangle {
                    Layout.fillWidth: true
                    height: 44
                    color: "#fafafa"
                    border.color: toUserIdInput.activeFocus ? "#1890ff" : "#d9d9d9"
                    border.width: 1
                    radius: 4
                    
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 12
                        spacing: 8
                        
                        Text {
                            text: "👤"
                            font.pixelSize: 16
                        }
                        
                        TextInput {
                            id: toUserIdInput
                            Layout.fillWidth: true
                            verticalAlignment: TextInput.AlignVCenter
                            font.pixelSize: 14
                            color: "#262626"
                            selectByMouse: true
                            
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: "输入对方的用户 ID"
                                font.pixelSize: 14
                                color: "#bfbfbf"
                                visible: !toUserIdInput.text && !toUserIdInput.activeFocus
                            }
                        }
                    }
                }
            }
            
            // 消息内容
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8
                
                RowLayout {
                    Layout.fillWidth: true
                    
                    Text {
                        text: "消息内容 *"
                        font.pixelSize: 14
                        font.bold: true
                        color: "#262626"
                    }
                    
                    Item {
                        Layout.fillWidth: true
                    }
                    
                    Text {
                        id: charCount
                        text: messageInput.text.length + "/500"
                        font.pixelSize: 12
                        color: messageInput.text.length > 500 ? "#ff4d4f" : "#8c8c8c"
                    }
                }
                
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 200
                    color: "#fafafa"
                    border.color: messageInput.activeFocus ? "#1890ff" : "#d9d9d9"
                    border.width: 1
                    radius: 4
                    
                    ScrollView {
                        anchors.fill: parent
                        anchors.margins: 12
                        
                        TextArea {
                            id: messageInput
                            font.pixelSize: 14
                            color: "#262626"
                            wrapMode: TextArea.Wrap
                            selectByMouse: true
                            background: Rectangle {
                                color: "transparent"
                            }
                            
                            placeholderText: "请输入消息内容..."
                            placeholderTextColor: "#bfbfbf"
                        }
                    }
                }
            }
            
            // 消息类型选择
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8
                
                Text {
                    text: "消息类型"
                    font.pixelSize: 14
                    font.bold: true
                    color: "#262626"
                }
                
                RowLayout {
                    spacing: 20
                    
                    RowLayout {
                        spacing: 8
                        
                        Rectangle {
                            width: 18
                            height: 18
                            radius: 9
                            border.color: "#1890ff"
                            border.width: 2
                            color: isGroupMsg ? "transparent" : "#1890ff"
                            
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: isGroupMsg = false
                            }
                        }
                        
                        Text {
                            text: "单聊"
                            font.pixelSize: 14
                            color: "#262626"
                        }
                    }
                    
                    RowLayout {
                        spacing: 8
                        
                        Rectangle {
                            width: 18
                            height: 18
                            radius: 9
                            border.color: "#1890ff"
                            border.width: 2
                            color: isGroupMsg ? "#1890ff" : "transparent"
                            
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: isGroupMsg = true
                            }
                        }
                        
                        Text {
                            text: "群聊"
                            font.pixelSize: 14
                            color: "#262626"
                        }
                    }
                }
            }
            
            // 状态提示
            Text {
                id: statusText
                Layout.fillWidth: true
                text: ""
                font.pixelSize: 12
                wrapMode: Text.WordWrap
                visible: text !== ""
            }
            
            Item {
                Layout.fillHeight: true
            }
        }
        
        // 底部按钮
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            
            Item {
                Layout.fillWidth: true
            }
            
            // 清空按钮
            Rectangle {
                width: 100
                height: 40
                color: clearButton.pressed ? "#f0f0f0" : (clearButton.containsMouse ? "#fafafa" : "white")
                border.color: "#d9d9d9"
                border.width: 1
                radius: 4
                
                Text {
                    anchors.centerIn: parent
                    text: "清空"
                    font.pixelSize: 14
                    color: "#595959"
                }
                
                MouseArea {
                    id: clearButton
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    
                    onClicked: {
                        toUserIdInput.text = ""
                        messageInput.text = ""
                        statusText.text = ""
                        statusText.color = "#262626"
                    }
                }
            }
            
            // 发送按钮
            Rectangle {
                width: 120
                height: 40
                color: sendButton.pressed ? "#0050b3" : (sendButton.containsMouse ? "#40a9ff" : "#1890ff")
                radius: 4
                
                Text {
                    anchors.centerIn: parent
                    text: "发送消息"
                    font.pixelSize: 14
                    font.bold: true
                    color: "white"
                }
                
                MouseArea {
                    id: sendButton
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    
                    onClicked: {
                        if (toUserIdInput.text === "") {
                            statusText.text = "❌ 请输入接收者 UID"
                            statusText.color = "#ff4d4f"
                            return
                        }
                        
                        if (messageInput.text === "") {
                            statusText.text = "❌ 请输入消息内容"
                            statusText.color = "#ff4d4f"
                            return
                        }
                        
                        if (messageInput.text.length > 500) {
                            statusText.text = "❌ 消息内容不能超过 500 字符"
                            statusText.color = "#ff4d4f"
                            return
                        }
                        
                        statusText.text = "⏳ 正在发送..."
                        statusText.color = "#1890ff"
                        
                        // 调用发送消息（通过 ViewModel）
                        // 注意：这个是测试页面，实际应该使用 messageListUIState.sendMessage()
                        messageListUIState.sendMessage(messageInput.text)
                    }
                }
            }
        }
    }
    
    // 内部状态
    property bool isGroupMsg: false
    
    // 消息已通过 messageListUIState 发送
    // 成功后会自动更新到消息列表
    Timer {
        id: messageSentTimer
        interval: 500
        onTriggered: {
            statusText.text = "✅ 消息已发送"
            statusText.color = "#52c41a"
            clearTimer.start()
        }
    }
    
    // 清空定时器
    Timer {
        id: clearTimer
        interval: 3000
        running: false
        repeat: false
        onTriggered: {
            messageInput.text = ""
            statusText.text = ""
        }
    }
}

