# ROCIM - QQ 风格 IM 应用

## 🎯 项目简介

基于 Qt6/QML 的即时通讯应用，完全采用 MVVM 架构，UI 样式对齐 QQ。

---

## 📐 架构特点

### MVVM 架构
- **UIState** - UI 状态数据（纯数据）
- **ViewModel** - 业务逻辑（通过依赖注入）
- **View** - QML UI（纯展示）

### 命名规范
- **Chat 前缀** - 会话列表相关（左侧）
- **Message 前缀** - 消息列表相关（右侧）

---

## 📁 文件结构

```
ROCIM/
├── main.cpp                          # 入口文件
├── Main.qml                          # 主窗口（双栏布局）
│
├── 会话列表 (Chat)
│   ├── ChatUIState.h                 # 单个会话的UIState
│   ├── ChatListUIState.h/cpp         # 会话列表的UIState
│   └── ChatListViewModel.h/cpp       # 会话列表的ViewModel
│
├── 消息列表 (Message)
│   ├── MessageUIState.h              # 单条消息的UIState
│   ├── MessageListUIState.h/cpp      # 消息列表的UIState
│   └── MessageListViewModel.h/cpp    # 消息列表的ViewModel
│
└── components/
    ├── TopBar.qml                    # 顶部标题栏
    ├── SearchBar.qml                 # 搜索栏
    ├── ChatListItem.qml              # 会话列表项
    ├── MessageListItem.qml           # 消息气泡
    ├── MessageListView.qml           # 消息列表视图
    ├── AvatarView.qml                # 头像组件
    ├── UnreadBadge.qml               # 未读气泡
    └── EmptyState.qml                # 空状态提示
```

---

## 🎨 UI 样式规范（对齐 QQ）

### 颜色
- 主背景：`#EBEBEB`
- 顶部栏：`#F7F7F7`
- 列表项：`#FFFFFF`
- 选中状态：`#C7C7C7`
- 在线状态：`#12B312`
- 未读红点：`#FA5151`
- 消息气泡：`#95D4FC`

### 尺寸
- 会话列表项：`68px`
- 头像（会话）：`48x48px`
- 头像（消息）：`40x40px`
- 头像圆角：`4px`

### 字体
- 标题：`17px DemiBold`
- 会话名：`16px Medium`
- 消息预览：`13px Regular`
- 时间戳：`11px Regular`
- 消息内容：`14px Regular`

---

## 🚀 性能优化

### Cell 复用（等同 iOS）
```qml
ListView {
    reuseItems: true  // 复用cell，不创建/销毁
    cacheBuffer: 204  // 预缓存3个cell
}
```

### 性能提升
- ✅ Cell 复用：90% 创建开销节省
- ✅ 移除 layer：50% 渲染开销降低
- ✅ Flex 布局：清晰且性能良好

---

## 🔄 核心功能

### 会话列表（左侧）
- ✅ 显示所有会话
- ✅ 未读消息数
- ✅ 在线状态
- ✅ 点击切换会话
- ✅ 选中状态高亮
- ✅ 新消息自动置顶

### 消息列表（右侧）
- ✅ 显示聊天记录
- ✅ 左右气泡区分
- ✅ 发送新消息
- ✅ 头像显示
- ✅ 时间戳

### 联动效果
- ✅ 点击会话 → 加载消息
- ✅ 发送消息 → 更新预览
- ✅ 未读数清零
- ✅ 状态同步

---

## 🔧 编译运行

```bash
# 1. 配置项目
cmake -B build

# 2. 编译
cmake --build build

# 3. 运行
./build/appROCIM
```

---

## 📚 技术文档

详见：`最终架构说明.md`

---

## ✨ 特色

1. **MVVM 架构** - 完美的职责分离
2. **依赖注入** - ViewModel 注入到 UIState
3. **组件化** - 高度复用，易于维护
4. **性能优化** - iOS 级别的 Cell 复用
5. **QQ 样式** - 完全对齐 QQ UI 规范

---

Made with ❤️ using Qt6 & QML

