cmake_minimum_required(VERSION 3.16)

project(ROCIM VERSION 0.1 LANGUAGES CXX)

# 设置 C++ 标准（SDK 需要 C++23）
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MSVC 编译器设置
if(MSVC)
    # 使用 UTF-8 编码
    add_compile_options(/utf-8)
    # 启用 C++ 异常处理
    add_compile_options(/EHsc)
    # 确保 __cplusplus 宏正确报告 C++ 标准版本 (Qt 要求)
    add_compile_options(/Zc:__cplusplus)
    # 禁用一些不必要的警告
    add_compile_options(/wd4251 /wd4275)
    # 多线程编译
    add_compile_options(/MP)
endif()

# 第三方库路径
set(THIRD_PARTY_DIR "${CMAKE_SOURCE_DIR}/third_party")
set(THIRD_PARTY_INCLUDE "${THIRD_PARTY_DIR}/include")
set(THIRD_PARTY_LIB "${THIRD_PARTY_DIR}/lib")
set(THIRD_PARTY_BIN "${THIRD_PARTY_DIR}/bin")

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

# 配置第三方库路径
message(STATUS "════════════════════════════════════════")
message(STATUS "  配置第三方依赖库")
message(STATUS "════════════════════════════════════════")
message(STATUS "  头文件: ${THIRD_PARTY_INCLUDE}")
message(STATUS "  静态库: ${THIRD_PARTY_LIB}")
message(STATUS "  动态库: ${THIRD_PARTY_BIN}")
message(STATUS "════════════════════════════════════════")

# 添加头文件和库路径
include_directories(${THIRD_PARTY_INCLUDE})
link_directories(${THIRD_PARTY_LIB})

# 查找需要的库文件
find_library(ROCIM_SDK_LIBRARY 
    NAMES rocim-sdk 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(BOOST_SYSTEM_LIBRARY 
    NAMES boost_system-vc143-mt-gd-x64-1_87 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(BOOST_JSON_LIBRARY 
    NAMES boost_json-vc143-mt-gd-x64-1_87 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(PROTOBUF_LIBRARY 
    NAMES libprotobuf 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(PROTOBUF_LITE_LIBRARY 
    NAMES libprotobuf-lite 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(MMKV_LIBRARY 
    NAMES mmkv 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(WCDB_LIBRARY 
    NAMES WCDB 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(SQLCIPHER_LIBRARY 
    NAMES sqlcipher 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(ZSTD_LIBRARY 
    NAMES zstd 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(SSL_LIBRARY 
    NAMES libssl 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(CRYPTO_LIBRARY 
    NAMES libcrypto 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(SPDLOG_LIBRARY 
    NAMES spdlog 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

find_library(FMT_LIBRARY 
    NAMES fmt 
    PATHS ${THIRD_PARTY_LIB} 
    NO_DEFAULT_PATH REQUIRED)

message(STATUS "")
message(STATUS "✅ 所有依赖库已找到:")
message(STATUS "   rocim-sdk:   ${ROCIM_SDK_LIBRARY}")
message(STATUS "   Boost:       ${BOOST_SYSTEM_LIBRARY}")
message(STATUS "   Protobuf:    ${PROTOBUF_LIBRARY}")
message(STATUS "   MMKV:        ${MMKV_LIBRARY}")
message(STATUS "   WCDB:        ${WCDB_LIBRARY}")
message(STATUS "   SQLCipher:   ${SQLCIPHER_LIBRARY}")
message(STATUS "   OpenSSL:     ${SSL_LIBRARY}")
message(STATUS "   spdlog:      ${SPDLOG_LIBRARY}")
message(STATUS "   fmt:         ${FMT_LIBRARY}")
message(STATUS "════════════════════════════════════════")
message(STATUS "")

qt_add_executable(appROCIM
    main.cpp
    src/chatList/uistate/ChatUIState.h
    src/chatList/uistate/ChatListUIState.h
    src/chatList/uistate/ChatListUIState.cpp
    src/chatList/viewmodel/ChatListViewModel.h
    src/chatList/viewmodel/ChatListViewModel.cpp
    src/messageList/uistate/MessageUIState.h
    src/messageList/uistate/MessageListUIState.h
    src/messageList/uistate/MessageListUIState.cpp
    src/messageList/viewmodel/MessageListViewModel.h
    src/messageList/viewmodel/MessageListViewModel.cpp
    src/sdk/IMSDKTypes.h
    src/sdk/IMSDKManager.h
    src/sdk/IMSDKManager.cpp
    src/sdk/IMThreadPoolManager.h
    src/sdk/IMThreadPoolManager.cpp
    src/sdk/IMAuthManager.h
    src/sdk/IMAuthManager.cpp
    src/sdk/IMMessageManager.h
    src/sdk/IMMessageManager.cpp
    src/sdk/IMConversationManager.h
    src/sdk/IMConversationManager.cpp
    src/adapter/log/SpdlogAdapter.h
    src/adapter/log/SpdlogAdapter.cpp
)

qt_add_qml_module(appROCIM
    URI ROCIM
    VERSION 1.0
    QML_FILES
        Main.qml
        components/common/AvatarView.qml
        components/common/UnreadBadge.qml
        components/common/EmptyState.qml
        components/window/CustomTitleBar.qml
        components/window/WindowResizeHandler.qml
        components/window/ResizableSplitter.qml
        components/chatList/SearchBar.qml
        components/chatList/ChatListView.qml
        components/chatList/ChatListItem.qml
        components/messageList/MessageListView.qml
        components/messageList/MessageListItem.qml
        components/login/LoginView.qml
        components/chat/SendMessageView.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appROCIM PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appROCIM
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# 添加头文件路径
target_include_directories(appROCIM
    PRIVATE ${THIRD_PARTY_INCLUDE}
)

# 链接所有库
target_link_libraries(appROCIM
    PRIVATE 
    # Qt 库
    Qt6::Quick
    
    # rocim-sdk 静态库（必须在最前）
    ${ROCIM_SDK_LIBRARY}
    
    # Boost 库
    ${BOOST_SYSTEM_LIBRARY}
    ${BOOST_JSON_LIBRARY}
    
    # Protobuf
    ${PROTOBUF_LIBRARY}
    ${PROTOBUF_LITE_LIBRARY}
    
    # MMKV
    ${MMKV_LIBRARY}
    
    # WCDB (数据库)
    ${WCDB_LIBRARY}
    ${SQLCIPHER_LIBRARY}
    ${ZSTD_LIBRARY}
    
    # OpenSSL
    ${SSL_LIBRARY}
    ${CRYPTO_LIBRARY}
    
    # spdlog (日志)
    ${SPDLOG_LIBRARY}
    
    # fmt (格式化库)
    ${FMT_LIBRARY}
)

# Windows 平台需要的系统库
if(WIN32)
    target_link_libraries(appROCIM PRIVATE ws2_32 crypt32)
endif()

# Linux 平台需要的系统库
if(NOT WIN32)
    target_link_libraries(appROCIM PRIVATE pthread dl)
endif()

# Windows 平台：构建后自动拷贝运行时 DLL 到可执行文件目录
if(WIN32)
    # 拷贝第三方库 DLL
    add_custom_command(TARGET appROCIM POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${THIRD_PARTY_BIN}
        $<TARGET_FILE_DIR:appROCIM>
        COMMENT "拷贝运行时 DLL 文件到输出目录"
    )
    
    # 使用 windeployqt 自动部署 Qt 依赖
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${Qt6_DIR}/../../../bin")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET appROCIM POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                    --qmldir "${CMAKE_SOURCE_DIR}"
                    --no-translations
                    "$<TARGET_FILE:appROCIM>"
            COMMENT "使用 windeployqt 部署 Qt 依赖库"
        )
    else()
        message(WARNING "找不到 windeployqt，Qt DLL 需要手动复制")
    endif()
endif()

# 设置默认构建类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
    message(STATUS "🔧 Build type not specified, defaulting to Debug")
endif()

message(STATUS "🔧 Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "🔧 Compiler: ${CMAKE_CXX_COMPILER_ID}")

# MSVC 特定的链接器选项
if(MSVC)
    # Debug 配置
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        # 使用调试运行时库
        set_property(TARGET appROCIM PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreadedDebugDLL")
        message(STATUS "🔧 MSVC Runtime: MultiThreadedDebugDLL (Debug)")
    else()
        # Release 配置
        set_property(TARGET appROCIM PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
        # 链接器优化
        target_link_options(appROCIM PRIVATE 
            /OPT:REF           # 移除未引用的函数和数据
            /OPT:ICF           # 合并相同的函数
            /INCREMENTAL:NO    # 禁用增量链接
        )
        message(STATUS "🔧 MSVC Runtime: MultiThreadedDLL (Release)")
        message(STATUS "🔧 Link optimizations enabled: /OPT:REF /OPT:ICF")
    endif()
endif()

include(GNUInstallDirs)
install(TARGETS appROCIM
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
