# 飞机大战 - 安装指南

## 系统要求

- Windows 10/11
- Visual Studio 2019 或更高版本（包含C++编译器）
- CMake 3.16 或更高版本

## 安装方法

### 方法一：使用vcpkg（推荐）

1. **安装vcpkg**
   ```bash
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   ```

2. **将vcpkg添加到系统PATH**
   - 将 `C:\vcpkg` 添加到系统环境变量PATH中

3. **安装依赖库**
   ```bash
   vcpkg install sdl2:x64-windows
   vcpkg install sdl2-image:x64-windows
   vcpkg install sdl2-ttf:x64-windows
   ```

4. **编译游戏**
   ```bash
   build.bat
   ```

5. **运行游戏**
   ```bash
   run_game.bat
   ```

### 方法二：手动安装SDL2

1. **下载SDL2库**
   - 从 https://www.libsdl.org/download-2.0.php 下载SDL2
   - 从 https://www.libsdl.org/projects/SDL_image/ 下载SDL2_image
   - 从 https://www.libsdl.org/projects/SDL_ttf/ 下载SDL2_ttf

2. **解压到C盘根目录**
   ```
   C:\SDL2-2.28.5\
   C:\SDL2_image-2.6.3\
   C:\SDL2_ttf-2.22.0\
   ```

3. **使用简化版CMakeLists.txt**
   ```bash
   copy CMakeLists_simple.txt CMakeLists.txt
   build.bat
   ```

### 方法三：使用包管理器

如果你使用Chocolatey：
```bash
choco install cmake
choco install sdl2
```

如果你使用Scoop：
```bash
scoop install cmake
scoop install sdl2
```

## 编译说明

### 使用Visual Studio

1. 打开Visual Studio
2. 选择"打开文件夹"
3. 选择项目根目录
4. Visual Studio会自动检测CMakeLists.txt并配置项目
5. 按F5运行

### 使用命令行

```bash
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build . --config Release
```

## 故障排除

### 常见问题

1. **CMake未找到**
   - 确保CMake已安装并添加到PATH
   - 或使用Visual Studio的CMake工具

2. **SDL2库未找到**
   - 检查vcpkg是否正确安装
   - 确保库路径正确

3. **字体文件未找到**
   - 游戏会尝试使用系统默认字体
   - 如果中文显示异常，请确保系统安装了中文字体

4. **编译错误**
   - 确保使用C++17标准
   - 检查所有依赖库是否正确安装

### 调试模式

要编译调试版本：
```bash
cmake --build . --config Debug
```

## 游戏控制

- **WASD** 或 **方向键**: 移动飞机
- **空格键**: 射击
- **回车键**: 开始游戏/重新开始
- **ESC**: 退出游戏/返回菜单

## 游戏特性

- 经典垂直滚动射击游戏
- 多种敌机类型
- 碰撞检测系统
- 得分和生命值系统
- 中文界面
- 流畅的60FPS游戏体验

## 技术细节

- 使用SDL2进行图形渲染
- 面向对象设计
- 实时碰撞检测
- 随机敌机生成
- 背景滚动效果

如有问题，请检查控制台输出的错误信息。

