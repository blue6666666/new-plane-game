@echo off
echo 启动飞机大战游戏...
echo ==================

if exist "build\Release\PlaneWar.exe" (
    echo 找到游戏可执行文件，正在启动...
    cd build\Release
    PlaneWar.exe
) else if exist "build\Debug\PlaneWar.exe" (
    echo 找到游戏可执行文件（Debug版本），正在启动...
    cd build\Debug
    PlaneWar.exe
) else (
    echo 错误: 未找到游戏可执行文件
    echo 请先运行 build.bat 编译游戏
    pause
    exit /b 1
)

