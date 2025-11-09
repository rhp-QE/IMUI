import QtQuick
import QtQuick.Controls

// 可拖拽的分割线
Rectangle {
    id: root
    
    width: 4
    color: mouseArea.containsMouse || mouseArea.pressed ? "#CECECE" : "#ECECEC"  // 稍深的浅灰色系
    
    property var targetWindow: null
    
    // 节流定时器
    Timer {
        id: updateTimer
        interval: 8  // 更快的更新频率
        repeat: false
        onTriggered: {
            if (root.targetWindow && mouseArea.pressed) {
                root.targetWindow.leftPanelWidth = mouseArea.pendingWidth
            }
        }
    }
    
    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.SplitHCursor
        preventStealing: true
        
        property real startGlobalX: 0  // 使用全局坐标
        property int startPanelWidth: 0
        property int pendingWidth: 0
        
        onPressed: function(mouse) {
            if (!root.targetWindow) return
            
            // 转换为全局坐标
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startPanelWidth = root.targetWindow.leftPanelWidth
            pendingWidth = startPanelWidth
        }
        
        onPositionChanged: function(mouse) {
            if (!pressed || !root.targetWindow) return
            
            // 使用全局坐标计算 delta
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            var delta = globalPos.x - startGlobalX
            var newWidth = startPanelWidth + delta
            
            var totalWidth = root.targetWindow.width - 24 - 8  // 减去窗口边距(12*2)和间距(2+4+2)
            var minRightWidth = 400
            var maxLeftWidth = totalWidth - minRightWidth - 8
            
            // 限制范围
            newWidth = Math.max(300, Math.min(maxLeftWidth, newWidth))
            newWidth = Math.min(450, newWidth)
            
            pendingWidth = newWidth
            
            // 节流更新
            if (!updateTimer.running) {
                updateTimer.start()
            }
        }
        
        onReleased: {
            // 停止定时器并立即应用最后的宽度
            updateTimer.stop()
            if (root.targetWindow) {
                root.targetWindow.leftPanelWidth = pendingWidth
            }
        }
    }
    
    // 拖拽手柄
    Rectangle {
        anchors.centerIn: parent
        width: 3
        height: 50
        radius: 1.5
        color: "#666666"  // 深灰色
        visible: mouseArea.containsMouse
    }
}
