# IM SDK 集成说明

## 📝 概述

本项目已完成 ROCIM SDK 的基本集成，包括：

1. ✅ 登录页面 (`components/login/LoginView.qml`)
2. ✅ 发送消息页面 (`components/chat/SendMessageView.qml`)  
3. ✅ SDK 管理器 (`src/sdk/IMSDKManager.h/cpp`)
4. ✅ 所有第三方依赖库已拷贝到 `third_party/` 目录

## ⚠️ 当前问题

### 运行时库不匹配

当前 `third_party/lib/rocim-sdk.lib` 是使用 **Release** 配置编译的，使用的是 `MD_DynamicRelease` 运行时库。

但是项目使用 Debug 或 Release 模式编译时都会出现运行时库不匹配的错误。

### 解决方案

需要重新编译 SDK，生成 Debug 版本的库：

```bash
cd d:\Project\roc_im_sdk\roc-im-sdk
cmake --build build --config Debug
```

然后将 Debug 版本的库拷贝到本项目：

```bash
Copy-Item "d:\Project\roc_im_sdk\build\imsdk\Debug\rocim-sdk.lib" "d:\Project\IM\IM\third_party\lib\"
```

## 🎯 功能说明

### 1. 登录页面

位置：`components/login/LoginView.qml`

功能：
- 输入用户 UID 即可登录（无需密码）
- 可选输入 App ID（默认：`appid_0000`）
- 自动连接 SDK 管理器

使用：
- 启动应用自动显示登录页面
- 输入 UID 点击"登录"按钮
- 登录成功后自动跳转到主页面

### 2. 发送消息页面

位置：`components/chat/SendMessageView.qml`

功能：
- 输入接收者 UID
- 输入消息内容（最多 500 字符）
- 选择消息类型（单聊/群聊）
- 发送成功后自动清空表单

使用：
- 在主页面点击"+ 发消息"按钮
- 填写表单后点击"发送消息"
- 支持返回按钮返回主页面

### 3. SDK 管理器

位置：`src/sdk/IMSDKManager.h/cpp`

功能：
- 单例模式管理 SDK 生命周期
- 自动管理 Boost ASIO 线程池
- 提供登录、登出、发送消息等接口
- 通过 Qt 信号机制与 QML 交互

API：
- `void initialize()` - 初始化 SDK
- `void login(userId, appId, deviceId, token)` - 登录
- `void logout()` - 登出
- `void sendMessage(toUserId, content, isGroup)` - 发送消息
- `void enterChat(conversationId)` - 进入会话
- `void fetchConversations()` - 获取会话列表

信号：
- `loginSuccess()` - 登录成功
- `loginFailed(error)` - 登录失败
- `newMessageReceived(...)` - 收到新消息
- `messageSent(messageId)` - 消息发送成功
- `messageSendFailed(error)` - 消息发送失败

## 📦 项目结构

```
d:\Project\IM\IM\
├── components/
│   ├── login/
│   │   └── LoginView.qml           # 登录页面
│   ├── chat/
│   │   └── SendMessageView.qml     # 发送消息页面
│   ├── chatList/                   # 会话列表组件
│   ├── messageList/                # 消息列表组件
│   ├── window/                     # 窗口组件
│   └── common/                     # 通用组件
├── src/
│   ├── sdk/
│   │   ├── IMSDKManager.h          # SDK 管理器头文件
│   │   └── IMSDKManager.cpp        # SDK 管理器实现
│   ├── chatList/                   # 会话列表逻辑
│   └── messageList/                # 消息列表逻辑
├── third_party/
│   ├── include/                    # 所有头文件
│   ├── lib/                        # 所有静态库
│   └── bin/                        # 所有运行时 DLL
├── Main.qml                        # 主窗口（包含登录和页面导航）
├── CMakeLists.txt                  # CMake 配置
└── SDK_INTEGRATION.md              # 本文档
```

## 🚀 编译说明

### 前提条件

1. Visual Studio 2022 with C++23 support
2. Qt 6.10.0 (msvc2022_64)
3. CMake 3.16+

### 编译步骤

1. 打开 "x64 Native Tools Command Prompt for VS 2022"

2. 配置 CMake：
```bash
cd d:\Project\IM\IM
cmake -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:\Qt\6.10.0\msvc2022_64"
```

3. 编译项目（等SDK库准备好后）：
```bash
cmake --build build --config Debug
```

或者

```bash
cmake --build build --config Release
```

### 运行程序

```bash
build\Debug\appROCIM.exe
```

或

```bash
build\Release\appROCIM.exe
```

## 📌 注意事项

1. **C++标准**：项目使用 C++23 标准（SDK 要求）
2. **运行时库**：确保 SDK 库和项目使用相同的运行时库配置
3. **DLL 拷贝**：构建时会自动拷贝运行时 DLL 到可执行文件目录
4. **日志**：TODO - 需要实现 spdlog 适配器
5. **协程**：SDK 使用 C++20 协程和 Boost ASIO

## 🔄 下一步工作

- [ ] 实现 spdlog 日志适配器
- [ ] 完善错误处理
- [ ] 添加会话列表与 SDK 的集成
- [ ] 添加消息列表与 SDK 的集成
- [ ] 添加离线消息处理
- [ ] 添加消息状态显示
- [ ] 完善 UI 交互

## 📞 SDK API 参考

参考 SDK 示例：`d:\Project\roc_im_sdk\roc-im-sdk\examples\imsdk_demo.h`

主要接口：
- `init_sdk(config)` - 初始化 SDK
- `login_out()` - 登出
- `send_message(context, callback)` - 发送消息
- `messages_when_enter_chat(convId)` - 进入会话获取消息
- `convs_when_login()` - 登录后获取会话列表
- `on_messagee(callback)` - 注册消息回调

## 🐛 故障排除

### 链接错误：运行时库不匹配

错误信息：`error LNK2038: 检测到"RuntimeLibrary"的不匹配项`

解决方法：确保 SDK 库和项目使用相同的配置（Debug/Release）

### 找不到 DLL

确保 `third_party/bin/` 下的所有 DLL 已拷贝到可执行文件目录。

### 编译错误：找不到头文件

检查 `third_party/include/` 目录结构是否正确。

