import QtQuick
import QtQuick.Controls

// 自定义标题栏（浅灰色背景，顶部圆角）
Rectangle {
    id: root

    height: 32
    color: "#ECECEC"  // 稍深的浅灰色
    radius: 8

    property var targetWindow: null

    // 遮住底部圆角
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 8
        color: "#ECECEC"
    }

    // 窗口拖动（使用 DragHandler 消除闪动）
    DragHandler {
        id: dragHandler
        target: null
        grabPermissions: PointerHandler.CanTakeOverFromAnything
        
        onActiveChanged: {
            if (active && root.targetWindow) {
                root.targetWindow.startSystemMove()
            }
        }
    }

    // 双击最大化/还原
    TapHandler {
        acceptedButtons: Qt.LeftButton
        onDoubleTapped: {
            if (root.targetWindow) {
                if (root.targetWindow.visibility === Window.Maximized) {
                    root.targetWindow.showNormal()
                } else {
                    root.targetWindow.showMaximized()
                }
            }
        }
    }

    // 标题文字（优雅花体）
    Text {
        anchors.left: parent.left
        anchors.leftMargin: 12
        anchors.verticalCenter: parent.verticalCenter
        text: root.targetWindow ? root.targetWindow.title : ""
        font.family: "Segoe Script"  // 优雅花体字
        font.pixelSize: 16
        font.weight: Font.Bold  // 加粗
        font.letterSpacing: 0.5  // 字间距
        color: "#333333"  // 深灰色文字，与浅灰背景对比
        antialiasing: true  // 抗锯齿，让花体更平滑
    }

    // 窗口控制按钮
    Row {
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        spacing: 0

        // 最小化按钮
        Rectangle {
            width: 46
            height: 32
            color: minMouseArea.containsMouse ? "#E0E0E0" : "transparent"

            Text {
                anchors.centerIn: parent
                text: "−"
                font.pixelSize: 16
                color: "#333333"
            }

            MouseArea {
                id: minMouseArea
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    if (root.targetWindow) {
                        root.targetWindow.showMinimized()
                    }
                }
            }
        }

        // 最大化/还原按钮
        Rectangle {
            width: 46
            height: 32
            color: maxMouseArea.containsMouse ? "#E0E0E0" : "transparent"

            Text {
                anchors.centerIn: parent
                text: root.targetWindow && root.targetWindow.visibility === Window.Maximized ? "❐" : "☐"
                font.pixelSize: 14
                color: "#333333"
            }

            MouseArea {
                id: maxMouseArea
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    if (root.targetWindow) {
                        if (root.targetWindow.visibility === Window.Maximized) {
                            root.targetWindow.showNormal()
                        } else {
                            root.targetWindow.showMaximized()
                        }
                    }
                }
            }
        }

        // 关闭按钮
        Rectangle {
            width: 46
            height: 32
            color: closeMouseArea.containsMouse ? "#d9534f" : "transparent"

            Text {
                anchors.centerIn: parent
                text: "✕"
                font.pixelSize: 14
                color: closeMouseArea.containsMouse ? "#FFFFFF" : "#333333"
            }

            MouseArea {
                id: closeMouseArea
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    if (root.targetWindow) {
                        root.targetWindow.close()
                    }
                }
            }
        }
    }
}

