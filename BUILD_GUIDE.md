# ROCIM 项目构建指南

## 🔄 最近更新 (2025-11-03)

### ✅ 修复了两个关键问题

1. **编译错误**：添加了 `/Zc:__cplusplus` 标志，修复 Qt 对 C++ 标准的检测问题
2. **运行时错误**：配置了 `windeployqt` 自动部署 Qt 依赖库，解决 `Qt6Cored.dll` 缺失问题

### 📝 配置更新

- `CMakeLists.txt`：添加 MSVC 编译器标志和 Qt 自动部署
- `build.bat`：添加 `CMAKE_PREFIX_PATH` 指向 Qt 安装目录

现在可以直接运行 `build.bat` 进行一键编译和部署！

---

## 📋 项目概览

- **项目名称**: ROCIM (即时通讯客户端)
- **技术栈**: Qt 6.10.0 + QML + C++23
- **编译器**: MSVC 2022 (v19.44)
- **构建系统**: CMake + Ninja（推荐）或 Visual Studio 生成器
- **平台**: Windows 64-bit
- **特性**: C++20 协程 (boost::asio::awaitable), 事件流回调, 全局线程池单例
- **命名规范**: `snake_case` 函数名和变量名（遵循 IMSDK 标准）

## 🛠️ 开发工具路径

### 1. 编译器和构建工具

| 工具 | 路径 | 版本 |
|------|------|------|
| Visual Studio | `D:\Program Files\Microsoft Visual Studio\2022\Community` | 2022 Community |
| MSVC 编译器 | `D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\bin\Hostx64\x64\cl.exe` | 19.44.35219.0 |
| vcvars64.bat | `D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat` | - |
| CMake | `D:\Application\Cmake\bin\cmake.exe` | 4.2.0-rc1 |
| Ninja | `C:\Qt\Tools\Ninja\ninja.exe` | - |

### 2. Qt 框架

| 组件 | 路径 |
|------|------|
| Qt 安装目录 | `C:\Qt\6.10.0\msvc2022_64` |
| Qt CMake 配置 | `C:\Qt\6.10.0\msvc2022_64\lib\cmake\Qt6` |
| Qt 二进制文件 | `C:\Qt\6.10.0\msvc2022_64\bin` |
| Qt 工具目录 | `C:\Qt\Tools` |

### 3. 第三方依赖库

**基础路径**: `D:\Project\IM\IM\third_party`

```
third_party/
├── include/        # 头文件
├── lib/           # 静态库 (.lib)
└── bin/           # 动态库 (.dll)
```

**依赖列表**:
- rocim-sdk (IM SDK)
- Boost 1.87 (boost_system)
- Protobuf (libprotobuf)
- MMKV (mmkv)
- WCDB (WCDB)
- SQLCipher (sqlcipher)
- OpenSSL (libssl)
- spdlog (spdlog)
- fmt (fmt)

## 📦 项目结构

```
IM/
├── src/                    # C++ 源代码
│   ├── adapter/           # 适配器层
│   │   └── log/          # 日志适配器
│   ├── chatList/          # 聊天列表模块
│   │   ├── uistate/      # UI 状态类
│   │   │   ├── ChatUIState.h
│   │   │   ├── ChatListUIState.h
│   │   │   └── ChatListUIState.cpp
│   │   └── viewmodel/    # 视图模型类
│   │       ├── ChatListViewModel.h
│   │       └── ChatListViewModel.cpp
│   ├── messageList/       # 消息列表模块
│   │   ├── uistate/      # UI 状态类
│   │   │   ├── MessageUIState.h
│   │   │   ├── MessageListUIState.h
│   │   │   └── MessageListUIState.cpp
│   │   └── viewmodel/    # 视图模型类
│   │       ├── MessageListViewModel.h
│   │       └── MessageListViewModel.cpp
│   └── sdk/               # SDK 封装
│       ├── IMSDKManager.h
│       └── IMSDKManager.cpp
├── components/            # QML 组件
│   ├── auth/             # 认证相关组件
│   ├── chat/             # 聊天相关组件
│   ├── chatList/         # 聊天列表组件
│   ├── common/           # 通用组件
│   ├── login/            # 登录相关组件
│   ├── message/          # 消息相关组件
│   ├── messageList/      # 消息列表组件
│   └── window/           # 窗口相关组件
├── third_party/           # 第三方依赖
│   ├── include/          # 头文件
│   ├── lib/             # 静态库
│   └── bin/             # 动态库
├── build/                 # 构建输出目录
├── Main.qml              # QML 入口
├── main.cpp              # C++ 入口
├── CMakeLists.txt        # CMake 配置
├── build.bat             # 构建脚本
└── compile_commands.json # Clangd 配置文件
```

### 架构说明

项目采用 **MVVM (Model-View-ViewModel)** 架构模式：

- **UIState (Model层)**：纯数据类，包含 UI 所需的所有状态和数据
  - 使用 Q_PROPERTY 暴露给 QML
  - 通过信号通知数据变化
  - 不包含业务逻辑

- **ViewModel (ViewModel层)**：业务逻辑处理层
  - 响应 UIState 的用户操作请求
  - 调用 SDK 或其他服务
  - 更新 UIState 的数据

- **QML Components (View层)**：UI 界面
  - 绑定 UIState 的数据
  - 触发 UIState 的用户操作方法
  - 只关注展示逻辑

## 🚀 构建方法

### 方法一：使用 build.bat（推荐）

这是最简单、最全面的方法，会自动完成以下操作：
- 配置 CMake（使用 Ninja 生成器）
- 编译项目
- 自动部署 Qt 运行时库（通过 `windeployqt`）
- 复制第三方依赖 DLL
- 生成 `compile_commands.json`（供 clangd 使用）

**步骤**：

1. 打开 **x64 Native Tools Command Prompt for VS 2022**
2. 导航到项目目录：
   ```cmd
   cd D:\Project\IM\IM
   ```
3. 运行构建脚本：
   ```cmd
   build.bat
   ```

构建完成后，可执行文件位于 `build\appROCIM.exe`，所有依赖已自动部署。

**配置说明**：
- 使用 Ninja 生成器
- 自动设置 Qt 路径：`C:/Qt/6.10.0/msvc2022_64`
- 生成 `compile_commands.json` 用于代码补全

### 方法二：手动使用 Ninja（高级用户）

**注意**：现在 `build.bat` 已经使用 Ninja 生成器，通常不需要手动配置。

如果需要手动控制构建过程：

#### 步骤 1: 设置 MSVC 环境

```cmd
call "D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
```

#### 步骤 2: 配置 CMake

```cmd
cd D:\Project\IM\IM
mkdir build
cd build
cmake -G Ninja ^
      -DCMAKE_BUILD_TYPE=Debug ^
      -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ^
      -DCMAKE_PREFIX_PATH=C:/Qt/6.10.0/msvc2022_64 ^
      ..
```

#### 步骤 3: 编译

```cmd
cmake --build . --config Debug -j
```

编译完成后，Qt 依赖会自动部署到 `build/` 目录。

## 🔧 CMake 配置参数

### 必需参数

```cmake
CMAKE_PREFIX_PATH=C:/Qt/6.10.0/msvc2022_64  # Qt 安装路径（已在 build.bat 中配置）
```

### 推荐参数

```cmake
CMAKE_BUILD_TYPE=Debug                       # 构建类型: Debug/Release
CMAKE_EXPORT_COMPILE_COMMANDS=ON            # 生成 compile_commands.json（已启用）
```

### MSVC 特定参数（已自动配置）

```cmake
/Zc:__cplusplus                              # 正确报告 C++ 标准版本（Qt 要求）
/utf-8                                       # UTF-8 编码
/EHsc                                        # C++ 异常处理
```

### 生成器选择

- **Visual Studio 生成器**: 
  - 命令: `cmake -G "Visual Studio 17 2022" ..`
  - 优点: 可以在 Visual Studio IDE 中打开
  - 缺点: 不支持 `CMAKE_EXPORT_COMPILE_COMMANDS`
  
- **Ninja 生成器** (推荐):
  - 命令: `cmake -G Ninja ..`
  - 优点: 构建速度快，支持 `compile_commands.json`
  - 缺点: 需要单独安装 Ninja

## 📝 Clangd 配置

### compile_commands.json 生成

Clangd 需要 `compile_commands.json` 文件来提供智能提示。

**位置要求**: 
- 项目根目录: `D:\Project\IM\IM\compile_commands.json`
- 或构建目录: `D:\Project\IM\IM\build\compile_commands.json`

**生成方法**:
1. 必须使用 Ninja 生成器
2. 配置时添加 `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`
3. 配置完成后，`compile_commands.json` 会在 `build/` 目录生成
4. 复制到项目根目录（可选，但推荐）

**更新时机**:
- 修改 `CMakeLists.txt` 后
- 添加/删除源文件后
- 修改编译选项后
- 只需重新运行 CMake 配置即可，不需要完整编译

### Clangd 配置文件（可选）

在项目根目录创建 `.clangd` 文件：

```yaml
CompileFlags:
  Add: [-std=c++20]
  Remove: [-std:c++latest]  # MSVC 特有，clangd 不认识
  
Diagnostics:
  UnusedIncludes: Strict
  MissingIncludes: Strict
```

## ⚙️ 构建类型

| 类型 | 说明 | MSVC 运行时 | 优化 |
|------|------|-------------|------|
| Debug | 调试版本 | `/MDd` | 无优化，包含调试信息 |
| Release | 发布版本 | `/MD` | 完全优化 |
| RelWithDebInfo | 带调试信息的发布版本 | `/MD` | 优化 + 调试信息 |
| MinSizeRel | 最小体积发布版本 | `/MD` | 体积优化 |

**修改构建类型**:
```cmd
cmake -DCMAKE_BUILD_TYPE=Release ..
```

## 🐛 常见问题

### 1. Qt 编译错误：Too many errors emitted, stopping now

**错误**: 
```
Qt requires a C++17 compiler, and a suitable value for __cplusplus. 
On MSVC, you must pass the /Zc:__cplusplus option to the compiler.
Too many errors emitted, stopping now
```

**原因**: 
MSVC 编译器默认不正确报告 `__cplusplus` 宏的值，导致 Qt 无法识别 C++ 标准版本。

**解决方案**:
已在 `CMakeLists.txt` 中添加 `/Zc:__cplusplus` 编译器标志：
```cmake
if(MSVC)
    add_compile_options(/Zc:__cplusplus)
endif()
```

重新运行 `build.bat` 即可解决。

### 2. 运行时错误：找不到 Qt6Cored.dll

**错误**: 
```
由于找不到 Qt6Cored.dll, 无法继续执行代码。
重新安装程序可能会解决此问题。
```

**原因**: 
Qt 运行时 DLL 没有部署到可执行文件目录。

**解决方案**:
已在 `CMakeLists.txt` 中配置 `windeployqt` 自动部署：
```cmake
find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${Qt6_DIR}/../../../bin")
if(WINDEPLOYQT_EXECUTABLE)
    add_custom_command(TARGET appROCIM POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                --qmldir "${CMAKE_SOURCE_DIR}"
                --no-translations
                "$<TARGET_FILE:appROCIM>"
    )
endif()
```

重新编译后，所有 Qt 依赖库会自动复制到 `build/` 目录。

### 3. 找不到 MSVC 编译器

**错误**: `未找到 MSVC 编译器` 或 `No CMAKE_CXX_COMPILER could be found`

**解决方案**:
- 必须在 Visual Studio 开发者命令提示符中运行
- 或手动调用 `vcvars64.bat` 初始化环境

### 4. 找不到 Qt6

**错误**: `Could not find a package configuration file provided by "Qt6"`

**解决方案**:
- 确保设置了 `CMAKE_PREFIX_PATH`（已在 `build.bat` 中配置）
- 检查 Qt 安装路径是否正确：`C:/Qt/6.10.0/msvc2022_64`

### 5. 找不到 Ninja

**错误**: `ninja: command not found`

**解决方案**:
```cmd
set PATH=C:\Qt\Tools\Ninja;%PATH%
```

### 6. 不生成 compile_commands.json

**原因**: Visual Studio 生成器不支持此功能

**解决方案**: 必须使用 Ninja 生成器（已在 `build.bat` 中配置）

### 7. Qt License 错误

**错误**: `Cannot acquire license to use qtframework`

**解决方案**: 这是警告，不影响编译。如需屏蔽：
```cmd
set QTFRAMEWORK_BYPASS_LICENSE_CHECK=1
```

### 8. CMake 缓存导致头文件修改不生效

**错误**: 
```
error C2511: 'void IMMessageManager::process_messages(...)'
"IMMessageManager"中没有找到重载的成员函数
```

**现象**: 
- 明明已经修改了头文件和 cpp 文件
- 但编译器还在报旧的函数签名错误
- 增量编译无法检测到头文件变化

**原因**: 
CMake 缓存了旧的头文件信息，Visual Studio 生成器在某些情况下无法正确检测头文件的更改。

**解决方案**:
完全删除 build 目录重新编译：

```cmd
REM 方法1：使用 PowerShell
Remove-Item -Path build -Recurse -Force

REM 方法2：使用 clean.bat（如果有）
clean.bat

REM 然后重新编译
build.bat
```

**预防措施**:
- 修改头文件后，建议完全重新编译
- 如果遇到莫名其妙的编译错误，先删除 build 目录
- 使用 Ninja 生成器（已配置）比 Visual Studio 生成器更可靠

### 9. SDK 接口 const 修饰符不一致

**错误**: 
```
error C2664: 'void IMMessageManager::process_messages(const std::vector<std::shared_ptr<const MessageModel>> &)'
无法转换参数 1 从 'std::vector<std::shared_ptr<MessageModel>>' 到 'const std::vector<std::shared_ptr<const MessageModel>> &'
```

**原因**: 
IMSDK 的不同 API 返回的消息类型不一致：
- `OnMessageResult.real_time_msgs` → `std::vector<std::shared_ptr<const MessageModel>>`
- `LoadConvMessagesResult.messages` → `std::vector<std::shared_ptr<MessageModel>>`

C++ 中 `std::shared_ptr<T>` 和 `std::shared_ptr<const T>` 是不同类型，无法隐式转换。

**解决方案**:
使用模板函数同时支持两种类型：

```cpp
// 头文件
template<typename T>
void process_messages(const std::vector<std::shared_ptr<T>>& messages);

// cpp 文件
template<typename T>
void IMMessageManager::process_messages(const std::vector<std::shared_ptr<T>>& messages)
{
    // 实现
}

// 显式实例化
template void IMMessageManager::process_messages(const std::vector<std::shared_ptr<const MessageModel>>& messages);
template void IMMessageManager::process_messages(const std::vector<std::shared_ptr<MessageModel>>& messages);
```

## 📊 编译输出

### 输出位置

```
build/
├── appROCIM.exe              # 可执行文件
├── compile_commands.json     # 编译命令数据库
├── ROCIM/                    # QML 文件（已复制）
│   ├── Main.qml
│   └── components/
├── *.dll                     # Qt 运行时库（windeployqt 自动部署）
│   ├── Qt6Cored.dll
│   ├── Qt6Guid.dll
│   ├── Qt6Qmld.dll
│   └── ...（所有必需的 Qt 库）
├── qml/                      # QML 插件（自动部署）
├── platforms/                # Qt 平台插件
├── imageformats/             # 图片格式插件
└── [third_party DLLs]        # 第三方依赖（boost, protobuf 等）
```

**自动部署的内容**：
- ✅ Qt 核心库（Core, Gui, Qml, Quick 等）
- ✅ Qt 插件（platforms, qml, imageformats 等）
- ✅ 第三方依赖库（从 `third_party/bin/` 复制）
- ✅ MSVC 运行时库（vcruntime, msvcp 等）

### 运行程序

```cmd
cd build
appROCIM.exe
```

或直接双击 `build\appROCIM.exe`

**无需额外配置**，所有依赖已自动部署到位！

## 🔄 清理和重新构建

### 清理构建目录

```powershell
Remove-Item -Path build -Recurse -Force
```

或使用提供的脚本：
```cmd
clean.bat
```

### 完整重新构建

```cmd
clean.bat
build.bat
```

## 📌 注意事项

1. **环境隔离**: Visual Studio 环境变量仅在当前 shell 会话有效
2. **路径格式**: CMake 中使用正斜杠 `/` 或双反斜杠 `\\`
3. **并行编译**: 使用 `-j` 参数可加速编译
4. **增量编译**: 修改代码后只需运行 `cmake --build .`，无需重新配置
5. **依赖更新**: 如果更新第三方库，需要重新配置 CMake
6. **C++ 标准**: 项目使用 C++23（`-std:c++latest`），需要 MSVC 2022 或更新版本
7. **异常处理**: 已启用 `/EHsc`，可以使用 try-catch
8. **协程支持**: 使用 Boost.Asio 协程，需要 Boost 1.87+

## 🎯 快速参考

### 📝 一键编译命令（推荐）

**在 PowerShell 中执行**（当前 shell）：

```powershell
# 完整编译（清理 + 重新编译）
Remove-Item -Path build -Recurse -Force -ErrorAction SilentlyContinue; cmd /c "call `"D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && build.bat"

# 增量编译（推荐用于日常开发）
cmd /c "call `"D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && cd build && ninja"

# 复制 compile_commands.json 到根目录（供 clangd 使用）
Copy-Item build\compile_commands.json . -Force
```

### 日常开发流程

#### 方法 1: 使用 PowerShell（推荐）

```powershell
# 首次或完整重新编译
Remove-Item -Path build -Recurse -Force -ErrorAction SilentlyContinue
cmd /c "call `"D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && build.bat"

# 代码修改后增量编译
cmd /c "call `"D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && cd build && ninja"

# 运行程序
cd build
.\appROCIM.exe
```

#### 方法 2: 使用 VS 开发者命令提示符

```cmd
REM 1. 打开 x64 Native Tools Command Prompt for VS 2022

REM 2. 首次构建（或完整重新构建）
cd D:\Project\IM\IM
build.bat

REM 3. 代码修改后快速重新编译
cd build
ninja
REM 或
cmake --build . --config Debug

REM 4. 运行程序
appROCIM.exe
```

**说明**：
- `build.bat` 会自动完成所有配置和依赖部署
- 增量编译使用 `ninja` 或 `cmake --build .`
- `compile_commands.json` 会自动生成在 `build/` 目录

### 完整清理重新构建

#### PowerShell:
```powershell
Remove-Item -Path build -Recurse -Force
cmd /c "call `"D:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`" && build.bat"
```

#### CMD:
```cmd
cd D:\Project\IM\IM
clean.bat
build.bat
```

## 🚨 IMSDK 接口问题（需要反馈给 SDK 开发者）

### 问题 1: const 修饰符不一致 ⚠️

**问题描述**:

IMSDK 的不同 API 返回的消息类型 const 修饰符不一致，导致调用方无法使用统一的函数处理：

| API | 返回类型 | const 修饰 |
|-----|---------|-----------|
| `OnMessageResult.real_time_msgs` | `std::vector<std::shared_ptr<const MessageModel>>` | ✅ 有 const |
| `OnMessageResult.offline_not_received_msgs` | `std::vector<std::shared_ptr<const MessageModel>>` | ✅ 有 const |
| `OnMessageResult.offline_received_msgs` | `std::vector<std::shared_ptr<const MessageModel>>` | ✅ 有 const |
| `LoadConvMessagesResult.messages` | `std::vector<std::shared_ptr<MessageModel>>` | ❌ 无 const |

**位置**:
```cpp
// third_party/include/imsdk/src/include/model/message/MessageModel.h

// ✅ 有 const
struct OnMessageResult {
    std::vector<std::shared_ptr<const MessageModel>> real_time_msgs;
    std::vector<std::shared_ptr<const MessageModel>> offline_not_received_msgs;
    std::vector<std::shared_ptr<const MessageModel>> offline_received_msgs;
    // ...
};

// ❌ 无 const（不一致！）
struct LoadConvMessagesResult {
    std::vector<std::shared_ptr<MessageModel>> messages;  // 应该加 const
    int64_t cursor;
    bool has_more;
};
```

**影响**:

在 C++ 中，`std::shared_ptr<T>` 和 `std::shared_ptr<const T>` 是完全不同的类型，无法隐式转换。这导致：

1. 无法用一个函数处理所有消息列表
2. 必须使用模板或重载函数（增加代码复杂度）
3. 类型不一致容易引起混淆

**当前临时解决方案**:

使用模板函数 workaround：

```cpp
template<typename T>
void process_messages(const std::vector<std::shared_ptr<T>>& messages);

// 显式实例化两种类型
template void process_messages(const std::vector<std::shared_ptr<const MessageModel>>&);
template void process_messages(const std::vector<std::shared_ptr<MessageModel>>&);
```

**建议修改**:

**统一使用 `const` 修饰符**，因为消息接收后通常不需要修改：

```cpp
// ✅ 推荐：统一加 const
struct LoadConvMessagesResult {
    std::vector<std::shared_ptr<const MessageModel>> messages;  // 加上 const
    int64_t cursor;
    bool has_more;
};
```

**收益**:
- ✅ 类型一致，调用方代码更简洁
- ✅ 语义明确：消息是只读的
- ✅ 减少模板代码
- ✅ 更符合 C++ 最佳实践

---

## 📚 相关文档

- [Qt 6.10 文档](https://doc.qt.io/qt-6/)
- [CMake 文档](https://cmake.org/documentation/)
- [MSVC 编译器文档](https://docs.microsoft.com/en-us/cpp/)
- [Ninja 构建系统](https://ninja-build.org/)
- [Clangd 配置](https://clangd.llvm.org/config)

---

**最后更新**: 2025-11-03  
**维护者**: AI Assistant

## 📝 新增页面/模块指南

### 目录结构约定

新增功能模块时，遵循以下目录结构：

```
src/
└── <moduleName>/          # 模块名（如：contacts、profile 等）
    ├── uistate/          # UI 状态类
    │   ├── <Name>UIState.h
    │   ├── <Name>UIState.cpp
    │   └── <Item>UIState.h    # 列表项状态（如果需要）
    └── viewmodel/        # 视图模型类
        ├── <Name>ViewModel.h
        └── <Name>ViewModel.cpp

components/
└── <moduleName>/         # 对应的 QML 组件
    ├── <Name>View.qml
    └── <Name>Item.qml
```

### 步骤 1: 创建 UIState 类

在 `src/<moduleName>/uistate/` 目录下创建 UIState：

**示例：ContactsUIState.h**

```cpp
#ifndef CONTACTSUISTATE_H
#define CONTACTSUISTATE_H

#include <QObject>
#include <QQmlListProperty>

// 单个联系人状态（如果需要列表）
class ContactUIState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString userId READ userId CONSTANT)
    Q_PROPERTY(QString userName READ userName CONSTANT)
    Q_PROPERTY(QString avatar READ avatar CONSTANT)
    
public:
    explicit ContactUIState(const QString &userId,
                           const QString &userName,
                           const QString &avatar,
                           QObject *parent = nullptr)
        : QObject(parent)
        , m_userId(userId)
        , m_userName(userName)
        , m_avatar(avatar)
    {}
    
    QString userId() const { return m_userId; }
    QString userName() const { return m_userName; }
    QString avatar() const { return m_avatar; }
    
private:
    QString m_userId;
    QString m_userName;
    QString m_avatar;
};

// 联系人列表状态
class ContactsUIState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QQmlListProperty<ContactUIState> contacts READ contacts NOTIFY contactsChanged)
    Q_PROPERTY(int contactCount READ contactCount NOTIFY contactCountChanged)
    
public:
    explicit ContactsUIState(QObject *parent = nullptr);
    
    QQmlListProperty<ContactUIState> contacts();
    int contactCount() const { return m_contacts.count(); }
    
    // UI 调用的方法
    Q_INVOKABLE void loadContacts();
    Q_INVOKABLE void addContact(const QString &userId);
    
    // 依赖注入接口（供 ViewModel 调用）
    using LoadContactsFunc = std::function<void()>;
    void injectLoadContacts(LoadContactsFunc func) { m_loadContactsFunc = func; }
    
    // ViewModel 更新数据的接口
    void appendContact(ContactUIState *contact);
    void clearContacts();
    
signals:
    void contactsChanged();
    void contactCountChanged();
    
private:
    QList<ContactUIState*> m_contacts;
    LoadContactsFunc m_loadContactsFunc;
    
    static qsizetype contactsCount(QQmlListProperty<ContactUIState> *property);
    static ContactUIState* contactsAt(QQmlListProperty<ContactUIState> *property, qsizetype index);
};

#endif // CONTACTSUISTATE_H
```

### 步骤 2: 创建 ViewModel 类

在 `src/<moduleName>/viewmodel/` 目录下创建 ViewModel：

**示例：ContactsViewModel.h**

```cpp
#ifndef CONTACTSVIEWMODEL_H
#define CONTACTSVIEWMODEL_H

#include <QObject>
#include "../uistate/ContactsUIState.h"

class ContactsViewModel : public QObject
{
    Q_OBJECT
    
public:
    explicit ContactsViewModel(ContactsUIState *uiState, QObject *parent = nullptr);
    
private:
    void handleLoadContacts();
    void loadContactsFromSDK();
    
private:
    ContactsUIState *m_uiState;
};

#endif // CONTACTSVIEWMODEL_H
```

**示例：ContactsViewModel.cpp**

```cpp
#include "ContactsViewModel.h"
#include "../../sdk/IMSDKManager.h"

ContactsViewModel::ContactsViewModel(ContactsUIState *uiState, QObject *parent)
    : QObject(parent)
    , m_uiState(uiState)
{
    // 注入依赖
    m_uiState->injectLoadContacts([this]() {
        handleLoadContacts();
    });
}

void ContactsViewModel::handleLoadContacts()
{
    // 调用 SDK 加载数据
    loadContactsFromSDK();
}

void ContactsViewModel::loadContactsFromSDK()
{
    m_uiState->clearContacts();
    
    // 从 SDK 获取联系人数据
    // auto contacts = IMSDKManager::instance()->getContacts();
    
    // 示例：添加模拟数据
    m_uiState->appendContact(new ContactUIState("user1", "张三", "avatar1.png", m_uiState));
    m_uiState->appendContact(new ContactUIState("user2", "李四", "avatar2.png", m_uiState));
}
```

### 步骤 3: 创建 QML 组件

在 `components/<moduleName>/` 目录下创建 QML 文件：

**示例：ContactsView.qml**

```qml
import QtQuick
import QtQuick.Controls

Item {
    id: root
    
    ListView {
        anchors.fill: parent
        model: contactsUIState.contacts
        
        delegate: ContactItem {
            width: ListView.view.width
            userId: model.userId
            userName: model.userName
            avatar: model.avatar
        }
    }
    
    Component.onCompleted: {
        contactsUIState.loadContacts()
    }
}
```

### 步骤 4: 更新 CMakeLists.txt

添加新文件到 `CMakeLists.txt`：

```cmake
qt_add_executable(appROCIM
    main.cpp
    # ... 现有文件 ...
    
    # 新增模块
    src/<moduleName>/uistate/<Item>UIState.h
    src/<moduleName>/uistate/<Name>UIState.h
    src/<moduleName>/uistate/<Name>UIState.cpp
    src/<moduleName>/viewmodel/<Name>ViewModel.h
    src/<moduleName>/viewmodel/<Name>ViewModel.cpp
)

qt_add_qml_module(appROCIM
    URI ROCIM
    VERSION 1.0
    QML_FILES
        # ... 现有文件 ...
        components/<moduleName>/<Name>View.qml
        components/<moduleName>/<Name>Item.qml
)
```

### 步骤 5: 在 main.cpp 中注册

在 `main.cpp` 中创建并注册 UIState 和 ViewModel：

```cpp
#include "src/<moduleName>/uistate/<Name>UIState.h"
#include "src/<moduleName>/viewmodel/<Name>ViewModel.h"

int main(int argc, char *argv[])
{
    // ... 现有代码 ...
    
    // 创建新模块的 UIState 和 ViewModel
    ContactsUIState *contactsUIState = new ContactsUIState(&app);
    ContactsViewModel *contactsViewModel = new ContactsViewModel(contactsUIState, &app);
    Q_UNUSED(contactsViewModel);
    
    // 注册到 QML
    engine.rootContext()->setContextProperty("contactsUIState", contactsUIState);
    
    // ... 其余代码 ...
}
```

### 步骤 6: 重新编译

```cmd
cd D:\Project\IM\IM\build
cmake --build . --config Debug
```

### 头文件引用规则

- **UIState 引用 UIState**：使用相对路径
  ```cpp
  #include "OtherUIState.h"  // 同目录
  ```

- **ViewModel 引用 UIState**：使用相对路径
  ```cpp
  #include "../uistate/ContactsUIState.h"  // 上级目录的 uistate
  ```

- **跨模块引用**：使用相对路径
  ```cpp
  #include "../../otherModule/uistate/OtherUIState.h"
  ```

- **引用 SDK**：使用相对路径
  ```cpp
  #include "../../sdk/IMSDKManager.h"
  ```

### 命名约定

- **文件名**：使用 PascalCase，如 `ContactsUIState.h`
- **类名**：使用 PascalCase，如 `ContactsUIState`
- **成员变量**：使用 `m_` 前缀，如 `m_contacts`
- **信号**：使用 `Changed` 后缀，如 `contactsChanged`
- **QML 属性**：使用 camelCase，如 `contactCount`

---

## 🎯 修复历史

### 2025-11-03
- ✅ 修复编译错误：添加 `/Zc:__cplusplus` MSVC 编译器标志
- ✅ 修复运行时错误：配置 `windeployqt` 自动部署 Qt 依赖
- ✅ 更新 `build.bat`：添加 Qt 路径配置
- ✅ 完善构建文档：添加常见问题解决方案
- ✅ 重构目录结构：将 UIState 和 ViewModel 分离到不同子目录
- ✅ 添加新增页面/模块指南

### 2025-11-04
- ✅ 重构 SDK 架构：使用 C++20 协程（`boost::asio::awaitable`）+ 事件流回调
- ✅ 实现全局线程池单例（`IMThreadPoolManager`）
- ✅ 拆分 SDK 管理器：`IMAuthManager`、`IMMessageManager`、`IMConversationManager`
- ✅ 统一命名规范：函数名和变量名使用 `snake_case`（遵循 IMSDK 标准）
- ✅ 修复 CMake 缓存问题：添加"完全删除 build 目录"解决方案
- ✅ 修复 SDK const 不一致问题：使用模板函数处理两种消息类型
- ✅ 修复运行时错误：将登录逻辑从 QML 直接调用改为 MVVM 架构
- ✅ 添加 IMSDK 接口问题章节：记录需要反馈给 SDK 开发者的问题
- ✅ 添加一键编译命令：方便 PowerShell 快速编译


