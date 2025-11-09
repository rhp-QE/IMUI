import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    color: "#f5f5f5"
    
    signal loginSuccess()
    
    ColumnLayout {
        anchors.centerIn: parent
        width: 400
        spacing: 20
        
        // Logo 区域
        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            width: 80
            height: 80
            radius: 40
            color: "#1890ff"
            
            Text {
                anchors.centerIn: parent
                text: "IM"
                font.pixelSize: 32
                font.bold: true
                color: "white"
            }
        }
        
        // 标题
        Text {
            Layout.alignment: Qt.AlignHCenter
            text: "ROCIM 登录"
            font.pixelSize: 24
            font.bold: true
            color: "#262626"
        }
        
        // 登录表单
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 280
            color: "white"
            radius: 8
            border.color: "#d9d9d9"
            border.width: 1
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 30
                spacing: 20
                
                // 用户 ID 输入
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    
                    Text {
                        text: "用户 ID"
                        font.pixelSize: 14
                        color: "#595959"
                    }
                    
                    Rectangle {
                        Layout.fillWidth: true
                        height: 40
                        color: "#fafafa"
                        border.color: userIdInput.activeFocus ? "#1890ff" : "#d9d9d9"
                        border.width: 1
                        radius: 4
                        
                        TextInput {
                            id: userIdInput
                            anchors.fill: parent
                            anchors.leftMargin: 12
                            anchors.rightMargin: 12
                            verticalAlignment: TextInput.AlignVCenter
                            font.pixelSize: 14
                            color: "#262626"
                            selectByMouse: true
                            
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: "请输入您的用户 ID"
                                font.pixelSize: 14
                                color: "#bfbfbf"
                                visible: !userIdInput.text && !userIdInput.activeFocus
                            }
                        }
                    }
                }
                
                // App ID (可选，默认值)
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    
                    Text {
                        text: "App ID (可选)"
                        font.pixelSize: 14
                        color: "#595959"
                    }
                    
                    Rectangle {
                        Layout.fillWidth: true
                        height: 40
                        color: "#fafafa"
                        border.color: appIdInput.activeFocus ? "#1890ff" : "#d9d9d9"
                        border.width: 1
                        radius: 4
                        
                        TextInput {
                            id: appIdInput
                            anchors.fill: parent
                            anchors.leftMargin: 12
                            anchors.rightMargin: 12
                            verticalAlignment: TextInput.AlignVCenter
                            font.pixelSize: 14
                            color: "#262626"
                            text: "appid_0000"
                            selectByMouse: true
                        }
                    }
                }
                
                // 错误提示
                Text {
                    id: errorText
                    Layout.fillWidth: true
                    text: ""
                    font.pixelSize: 12
                    color: "#ff4d4f"
                    visible: text !== ""
                    wrapMode: Text.WordWrap
                }
                
                // 登录按钮
                Rectangle {
                    Layout.fillWidth: true
                    height: 40
                    color: loginButton.pressed ? "#0050b3" : (loginButton.containsMouse ? "#40a9ff" : "#1890ff")
                    radius: 4
                    
                    Text {
                        anchors.centerIn: parent
                        text: "登录"
                        font.pixelSize: 16
                        font.bold: true
                        color: "white"
                    }
                    
                    MouseArea {
                        id: loginButton
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        
                        onClicked: {
                            if (userIdInput.text === "") {
                                errorText.text = "请输入用户 ID"
                                return
                            }
                            
                            errorText.text = ""
                            
                            // 调用登录（通过 ViewModel）
                            chatListUIState.login(
                                userIdInput.text,
                                appIdInput.text,
                                "device_0000",
                                "token_mock"
                            )
                        }
                    }
                }
            }
        }
        
        // 提示信息
        Text {
            Layout.alignment: Qt.AlignHCenter
            text: "提示：这是演示版本，无需密码即可登录"
            font.pixelSize: 12
            color: "#8c8c8c"
        }
    }
    
    // 监听登录状态
    Connections {
        target: chatListUIState
        
        function onLoginSuccess() {
            console.log("登录成功")
            root.loginSuccess()
        }
        
        function onLoginFailed(error) {
            console.log("登录失败:", error)
            errorText.text = "登录失败: " + error
        }
    }
}

