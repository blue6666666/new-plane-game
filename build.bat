@echo off
echo 飞机大战 - 构建脚本
echo ==================

echo 检查CMake是否安装...
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未找到CMake，请先安装CMake
    pause
    exit /b 1
)

echo 检查vcpkg是否安装...
if not exist "C:\vcpkg\vcpkg.exe" (
    echo 警告: 未找到vcpkg，请确保已安装vcpkg并设置环境变量
    echo 或者手动安装SDL2依赖库
)

echo 创建构建目录...
if not exist "build" mkdir build
cd build

echo 配置项目...
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
if %errorlevel% neq 0 (
    echo 错误: CMake配置失败
    pause
    exit /b 1
)

echo 编译项目...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo 错误: 编译失败
    pause
    exit /b 1
)

echo 构建完成！
echo 可执行文件位置: build\Release\PlaneWar.exe
echo 运行游戏请执行: build\Release\PlaneWar.exe
pause

