import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    
    signal loginSuccess()
    
    Rectangle {
        anchors.fill: parent
        color: "#F5F5F5"
        
        // 居中的登录框
        Rectangle {
            width: 400
            height: 300
            anchors.centerIn: parent
            color: "white"
            radius: 12
            
            // 阴影效果
            layer.enabled: true
            layer.effect: Item {
                ShaderEffect {
                    property variant source
                }
            }
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 40
                spacing: 20
                
                // 标题
                Text {
                    text: "ROCIM 登录"
                    font.pixelSize: 28
                    font.bold: true
                    color: "#333333"
                    Layout.alignment: Qt.AlignHCenter
                }
                
                // 用户ID输入框
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    
                    Text {
                        text: "用户 ID"
                        font.pixelSize: 14
                        color: "#666666"
                    }
                    
                    TextField {
                        id: userIdInput
                        Layout.fillWidth: true
                        placeholderText: "请输入您的用户 ID"
                        font.pixelSize: 14
                        
                        background: Rectangle {
                            color: userIdInput.activeFocus ? "#F0F8FF" : "#F5F5F5"
                            border.color: userIdInput.activeFocus ? "#4A90E2" : "#E0E0E0"
                            border.width: 2
                            radius: 6
                        }
                        
                        // 回车登录
                        Keys.onReturnPressed: loginButton.clicked()
                    }
                }
                
                // 状态提示
                Text {
                    id: statusText
                    Layout.fillWidth: true
                    Layout.preferredHeight: 20
                    font.pixelSize: 12
                    color: "#FF6B6B"
                    horizontalAlignment: Text.AlignHCenter
                    visible: text.length > 0
                }
                
                Item {
                    Layout.fillHeight: true
                }
                
                // 登录按钮
                Button {
                    id: loginButton
                    Layout.fillWidth: true
                    Layout.preferredHeight: 45
                    text: "登 录"
                    enabled: userIdInput.text.length > 0
                    
                    background: Rectangle {
                        color: loginButton.enabled ? 
                               (loginButton.pressed ? "#3A7BC8" : "#4A90E2") : 
                               "#CCCCCC"
                        radius: 8
                    }
                    
                    contentItem: Text {
                        text: loginButton.text
                        font.pixelSize: 16
                        font.bold: true
                        color: "white"
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    
                    onClicked: {
                        if (userIdInput.text.trim().length === 0) {
                            statusText.text = "请输入用户 ID"
                            return
                        }
                        
                        statusText.text = "正在登录..."
                        statusText.color = "#4A90E2"
                        
                        // 调用登录（通过 ViewModel）
                        chatListUIState.login(
                            userIdInput.text.trim(),
                            "appid_0000",
                            "did_0000",
                            "token_mock"
                        )
                    }
                }
            }
        }
    }
    
    // 监听登录结果
    Connections {
        target: chatListUIState
        
        onLoginSuccess: {
            statusText.text = "登录成功！"
            statusText.color = "#4CAF50"
            
            // 延迟跳转
            loginSuccessTimer.start()
        }
        
        onLoginFailed: function(error) {
            statusText.text = "登录失败: " + error
            statusText.color = "#FF6B6B"
        }
    }
    
    Timer {
        id: loginSuccessTimer
        interval: 500
        onTriggered: {
            root.loginSuccess()
        }
    }
}

