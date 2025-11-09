import QtQuick
import QtQuick.Controls

// 窗口边框调整大小处理器
Item {
    id: root

    property var targetWindow: null
    property int borderWidth: 4  // 边框拖拽区域宽度

    // 上边框
    MouseArea {
        x: borderWidth
        y: 0
        width: parent.width - borderWidth * 2
        height: borderWidth
        cursorShape: Qt.SizeVerCursor
        
        property real startGlobalY
        property int startHeight
        property int startY

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalY = globalPos.y
            startHeight = root.targetWindow.height
            startY = root.targetWindow.y
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var delta = globalPos.y - startGlobalY
                var newHeight = startHeight - delta
                var newY = startY + delta
                
                if (newHeight >= root.targetWindow.minimumHeight) {
                    root.targetWindow.height = newHeight
                    root.targetWindow.y = newY
                }
            }
        }
    }

    // 下边框
    MouseArea {
        x: borderWidth
        y: parent.height - borderWidth
        width: parent.width - borderWidth * 2
        height: borderWidth
        cursorShape: Qt.SizeVerCursor
        
        property real startGlobalY
        property int startHeight

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalY = globalPos.y
            startHeight = root.targetWindow.height
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var delta = globalPos.y - startGlobalY
                var newHeight = startHeight + delta
                
                if (newHeight >= root.targetWindow.minimumHeight) {
                    root.targetWindow.height = newHeight
                }
            }
        }
    }

    // 左边框
    MouseArea {
        x: 0
        y: borderWidth
        width: borderWidth
        height: parent.height - borderWidth * 2
        cursorShape: Qt.SizeHorCursor
        
        property real startGlobalX
        property int startWidth
        property int startX

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startWidth = root.targetWindow.width
            startX = root.targetWindow.x
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var delta = globalPos.x - startGlobalX
                var newWidth = startWidth - delta
                var newX = startX + delta
                
                if (newWidth >= root.targetWindow.minimumWidth) {
                    root.targetWindow.width = newWidth
                    root.targetWindow.x = newX
                }
            }
        }
    }

    // 右边框
    MouseArea {
        x: parent.width - borderWidth
        y: borderWidth
        width: borderWidth
        height: parent.height - borderWidth * 2
        cursorShape: Qt.SizeHorCursor
        
        property real startGlobalX
        property int startWidth

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startWidth = root.targetWindow.width
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var delta = globalPos.x - startGlobalX
                var newWidth = startWidth + delta
                
                if (newWidth >= root.targetWindow.minimumWidth) {
                    root.targetWindow.width = newWidth
                }
            }
        }
    }

    // 左上角
    MouseArea {
        x: 0
        y: 0
        width: borderWidth
        height: borderWidth
        cursorShape: Qt.SizeFDiagCursor
        
        property real startGlobalX
        property real startGlobalY
        property int startWidth
        property int startHeight
        property int startX
        property int startY

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startGlobalY = globalPos.y
            startWidth = root.targetWindow.width
            startHeight = root.targetWindow.height
            startX = root.targetWindow.x
            startY = root.targetWindow.y
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var deltaX = globalPos.x - startGlobalX
                var deltaY = globalPos.y - startGlobalY
                var newWidth = startWidth - deltaX
                var newHeight = startHeight - deltaY
                var newX = startX + deltaX
                var newY = startY + deltaY
                
                if (newWidth >= root.targetWindow.minimumWidth && newHeight >= root.targetWindow.minimumHeight) {
                    root.targetWindow.width = newWidth
                    root.targetWindow.height = newHeight
                    root.targetWindow.x = newX
                    root.targetWindow.y = newY
                }
            }
        }
    }

    // 右上角
    MouseArea {
        x: parent.width - borderWidth
        y: 0
        width: borderWidth
        height: borderWidth
        cursorShape: Qt.SizeBDiagCursor
        
        property real startGlobalX
        property real startGlobalY
        property int startWidth
        property int startHeight
        property int startY

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startGlobalY = globalPos.y
            startWidth = root.targetWindow.width
            startHeight = root.targetWindow.height
            startY = root.targetWindow.y
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var deltaX = globalPos.x - startGlobalX
                var deltaY = globalPos.y - startGlobalY
                var newWidth = startWidth + deltaX
                var newHeight = startHeight - deltaY
                var newY = startY + deltaY
                
                if (newWidth >= root.targetWindow.minimumWidth && newHeight >= root.targetWindow.minimumHeight) {
                    root.targetWindow.width = newWidth
                    root.targetWindow.height = newHeight
                    root.targetWindow.y = newY
                }
            }
        }
    }

    // 左下角
    MouseArea {
        x: 0
        y: parent.height - borderWidth
        width: borderWidth
        height: borderWidth
        cursorShape: Qt.SizeBDiagCursor
        
        property real startGlobalX
        property real startGlobalY
        property int startWidth
        property int startHeight
        property int startX

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startGlobalY = globalPos.y
            startWidth = root.targetWindow.width
            startHeight = root.targetWindow.height
            startX = root.targetWindow.x
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var deltaX = globalPos.x - startGlobalX
                var deltaY = globalPos.y - startGlobalY
                var newWidth = startWidth - deltaX
                var newHeight = startHeight + deltaY
                var newX = startX + deltaX
                
                if (newWidth >= root.targetWindow.minimumWidth && newHeight >= root.targetWindow.minimumHeight) {
                    root.targetWindow.width = newWidth
                    root.targetWindow.height = newHeight
                    root.targetWindow.x = newX
                }
            }
        }
    }

    // 右下角
    MouseArea {
        x: parent.width - borderWidth
        y: parent.height - borderWidth
        width: borderWidth
        height: borderWidth
        cursorShape: Qt.SizeFDiagCursor
        
        property real startGlobalX
        property real startGlobalY
        property int startWidth
        property int startHeight

        onPressed: function(mouse) {
            if (!root.targetWindow) return
            var globalPos = mapToItem(null, mouse.x, mouse.y)
            startGlobalX = globalPos.x
            startGlobalY = globalPos.y
            startWidth = root.targetWindow.width
            startHeight = root.targetWindow.height
        }

        onPositionChanged: function(mouse) {
            if (pressed && root.targetWindow) {
                var globalPos = mapToItem(null, mouse.x, mouse.y)
                var deltaX = globalPos.x - startGlobalX
                var deltaY = globalPos.y - startGlobalY
                var newWidth = startWidth + deltaX
                var newHeight = startHeight + deltaY
                
                if (newWidth >= root.targetWindow.minimumWidth && newHeight >= root.targetWindow.minimumHeight) {
                    root.targetWindow.width = newWidth
                    root.targetWindow.height = newHeight
                }
            }
        }
    }
}

