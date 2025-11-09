import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "components/common"
import "components/window"
import "components/chatList"
import "components/messageList"
import "components/login"
import "components/chat"

// 主窗口 - 带登录和页面导航
Window {
    id: mainWindow
    
    width: 900
    height: 700
    visible: true
    title: qsTr("ROCIM")
    color: "transparent"  // 透明背景以显示圆角
    flags: Qt.Window | Qt.FramelessWindowHint  // 无边框窗口
    
    // 左侧面板宽度（可拖拽调整）
    property int leftPanelWidth: 300
    
    // 是否已登录（初始状态为未登录）
    property bool isLoggedIn: false

    // 主背景（8px圆角）
    Rectangle {
        anchors.fill: parent
        radius: 8
        color: "#ECECEC"  // 稍深的浅灰色背景
        clip: true
    }

    // 自定义标题栏
    CustomTitleBar {
        id: titleBar
        width: parent.width
        targetWindow: mainWindow
        z: 100
    }

    // 窗口边框调整大小处理器
    WindowResizeHandler {
        anchors.fill: parent
        targetWindow: mainWindow
        z: 99
    }
    
    // 监听登录状态
    Connections {
        target: chatListUIState
        onLoginSuccess: {
            console.log("登录成功，切换到主页面")
            mainWindow.isLoggedIn = true
            stackView.replace(mainPage)
        }
        onLoginFailed: function(error) {
            console.error("登录失败:", error)
        }
    }

    // 页面导航器
    StackView {
        id: stackView
        anchors.fill: parent
        anchors.topMargin: 32  // 标题栏高度
        
        initialItem: loginPage
        
        // 登录页面组件
        Component {
            id: loginPage
            
            LoginView {
            }
        }
        
        // 主页面组件（双栏布局）
        Component {
            id: mainPage
            
            Item {
                // ========== 左侧：会话列表卡片 ==========
                Rectangle {
                    x: 12
                    y: 0
                    width: mainWindow.leftPanelWidth
                    height: parent.height - 12
                    radius: 12
                    color: "#FFFFFF"
                    clip: true
                    
                    ColumnLayout {
                        anchors.fill: parent
                        spacing: 0
                        
                        // 顶部操作栏
                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 50
                            color: "#F8F8F8"
                            
                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 12
                                anchors.rightMargin: 12
                                spacing: 8
                                
                                Text {
                                    text: "会话列表"
                                    font.pixelSize: 14
                                    font.bold: true
                                    color: "#333333"
                                    Layout.fillWidth: true
                                }
                                
                                // 发送消息按钮
                                Button {
                                    Layout.preferredWidth: 80
                                    Layout.preferredHeight: 32
                                    text: "+ 发消息"
                                    
                                    background: Rectangle {
                                        color: parent.pressed ? "#3A7BC8" : "#4A90E2"
                                        radius: 6
                                    }
                                    
                                    contentItem: Text {
                                        text: parent.text
                                        font.pixelSize: 12
                                        color: "white"
                                        horizontalAlignment: Text.AlignHCenter
                                        verticalAlignment: Text.AlignVCenter
                                    }
                                    
                                    onClicked: {
                                        stackView.push(sendMessagePage)
                                    }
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
                        
                        // 会话列表
                        ChatListView {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                        }
                    }
                }

                // 可拖拽分割线（浅蓝色）
                ResizableSplitter {
                    x: 12 + mainWindow.leftPanelWidth + 2
                    y: 0
                    height: parent.height - 12
                    targetWindow: mainWindow
                }
                
                // ========== 右侧：消息列表卡片 ==========
                Rectangle {
                    x: 12 + mainWindow.leftPanelWidth + 2 + 4 + 2
                    y: 0
                    width: parent.width - 12 - mainWindow.leftPanelWidth - 8 - 12
                    height: parent.height - 12
                    radius: 12
                    color: "#FFFFFF"
                    clip: true
                    
                    MessageListView {
                        anchors.fill: parent
                    }
                }
            }
        }
        
        // 发送消息页面组件
        Component {
            id: sendMessagePage
            
            Rectangle {
                color: "#f5f5f5"
                
                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0
                    
                    // 顶部导航栏
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 50
                        color: "white"
                        
                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 16
                            spacing: 12
                            
                            // 返回按钮
                            Rectangle {
                                width: 32
                                height: 32
                                radius: 16
                                color: backButton.containsMouse ? "#f0f0f0" : "transparent"
                                
                                Text {
                                    anchors.centerIn: parent
                                    text: "←"
                                    font.pixelSize: 20
                                    color: "#262626"
                                }
                                
                                MouseArea {
                                    id: backButton
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: stackView.pop()
                                }
                            }
                            
                            Text {
                                text: "发送消息"
                                font.pixelSize: 16
                                font.bold: true
                                color: "#262626"
                            }
                            
                            Item {
                                Layout.fillWidth: true
                            }
                        }
                        
                        // 底部分隔线
                        Rectangle {
                            width: parent.width
                            height: 1
                            color: "#e8e8e8"
                            anchors.bottom: parent.bottom
                        }
                    }
                    
                    // 发送消息表单
                    SendMessageView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                    }
                }
            }
        }
    }
}
