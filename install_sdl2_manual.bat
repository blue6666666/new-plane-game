@echo off
echo 手动安装SDL2库
echo ================

echo 创建依赖库目录...
if not exist "libs" mkdir libs
if not exist "libs\SDL2" mkdir libs\SDL2
if not exist "libs\SDL2_image" mkdir libs\SDL2_image
if not exist "libs\SDL2_ttf" mkdir libs\SDL2_ttf

echo 请手动下载以下文件并放置到对应目录：
echo.
echo 1. SDL2-2.28.5-win32-x64.zip
echo    下载地址: https://github.com/libsdl-org/SDL/releases/download/release-2.28.5/SDL2-2.28.5-win32-x64.zip
echo    解压到: libs\SDL2\
echo.
echo 2. SDL2_image-2.6.3-win32-x64.zip
echo    下载地址: https://github.com/libsdl-org/SDL_image/releases/download/release-2.6.3/SDL2_image-2.6.3-win32-x64.zip
echo    解压到: libs\SDL2_image\
echo.
echo 3. SDL2_ttf-2.22.0-win32-x64.zip
echo    下载地址: https://github.com/libsdl-org/SDL_ttf/releases/download/release-2.22.0/SDL2_ttf-2.22.0-win32-x64.zip
echo    解压到: libs\SDL2_ttf\
echo.
echo 下载完成后，请运行 build_manual.bat 来编译游戏
pause

