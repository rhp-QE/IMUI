@echo off
chcp 65001 >nul
echo ════════════════════════════════════════════════════════════
echo   清理构建文件
echo ════════════════════════════════════════════════════════════
echo.

if exist "build" (
    echo 🗑️  删除 build 目录...
    rmdir /s /q build
    echo ✅ 清理完成
) else (
    echo ℹ️  build 目录不存在，无需清理
)

echo.
pause

