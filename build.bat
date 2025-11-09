@echo off
chcp 65001 >nul
echo ════════════════════════════════════════════════════════════
echo   ROCIM 项目构建脚本 (MSVC)
echo ════════════════════════════════════════════════════════════
echo.

REM 设置构建类型（可以改为 Release）
set BUILD_TYPE=Debug

REM 检查是否已经在开发者命令提示符环境中
where cl >nul 2>&1
if %errorlevel% neq 0 (
    echo ❌ 错误: 未找到 MSVC 编译器
    echo.
    echo 请在 "x64 Native Tools Command Prompt for VS 2022" 中运行此脚本
    echo 或者先运行: "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    echo.
    pause
    exit /b 1
)

echo ✅ 已找到 MSVC 编译器
echo.

REM 创建构建目录
if not exist "build" (
    mkdir build
    echo ✅ 创建构建目录: build\
) else (
    echo ℹ️  使用现有构建目录: build\
)
echo.

REM 进入构建目录
cd build

echo ════════════════════════════════════════════════════════════
echo   步骤 1: 配置 CMake
echo ════════════════════════════════════════════════════════════
cmake -G "Ninja" -DCMAKE_BUILD_TYPE=%BUILD_TYPE% -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_PREFIX_PATH=C:/Qt/6.10.0/msvc2022_64 ..
if %errorlevel% neq 0 (
    echo.
    echo ❌ CMake 配置失败
    cd ..
    pause
    exit /b 1
)

echo.
echo ════════════════════════════════════════════════════════════
echo   步骤 2: 编译项目
echo ════════════════════════════════════════════════════════════
cmake --build . --config %BUILD_TYPE% -j
if %errorlevel% neq 0 (
    echo.
    echo ❌ 编译失败
    cd ..
    pause
    exit /b 1
)

cd ..

echo.
echo ════════════════════════════════════════════════════════════
echo   ✅ 编译成功!
echo ════════════════════════════════════════════════════════════
echo.
echo   可执行文件位置: build\appROCIM.exe
echo   运行时 DLL 已自动拷贝到可执行文件目录
echo.
echo   运行程序: cd build ^&^& appROCIM.exe
echo.
pause

