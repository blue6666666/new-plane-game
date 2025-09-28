@echo off
echo 飞机大战 - 依赖安装脚本
echo ========================

echo 检查vcpkg是否安装...
if not exist "C:\vcpkg\vcpkg.exe" (
    echo 错误: 未找到vcpkg
    echo 请先安装vcpkg:
    echo 1. 下载vcpkg: git clone https://github.com/Microsoft/vcpkg.git
    echo 2. 运行: .\vcpkg\bootstrap-vcpkg.bat
    echo 3. 将C:\vcpkg添加到系统PATH环境变量
    pause
    exit /b 1
)

echo 安装SDL2依赖库...
echo 这可能需要几分钟时间，请耐心等待...

C:\vcpkg\vcpkg.exe install sdl2:x64-windows
if %errorlevel% neq 0 (
    echo 错误: SDL2安装失败
    pause
    exit /b 1
)

C:\vcpkg\vcpkg.exe install sdl2-image:x64-windows
if %errorlevel% neq 0 (
    echo 错误: SDL2-image安装失败
    pause
    exit /b 1
)

C:\vcpkg\vcpkg.exe install sdl2-ttf:x64-windows
if %errorlevel% neq 0 (
    echo 错误: SDL2-ttf安装失败
    pause
    exit /b 1
)

echo 依赖库安装完成！
echo 现在可以运行 build.bat 来编译游戏
pause

