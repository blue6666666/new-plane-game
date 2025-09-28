# 飞机大战游戏 (Plane War)

一个使用C++和SDL2开发的经典垂直滚动射击游戏，完全开源，支持中文界面。

## 🎮 游戏特性

- **经典玩法**：垂直滚动射击游戏
- **多种敌机**：基础敌机和Boss敌机
- **子弹系统**：玩家和敌机子弹，支持子弹相撞消失
- **碰撞检测**：精确的碰撞检测系统
- **得分系统**：击毁敌机获得分数
- **生命系统**：玩家有3条生命
- **中文界面**：完全中文化的游戏界面
- **背景效果**：动态滚动的小行星背景

## 🎯 游戏控制

- **WASD** 或 **方向键**：移动飞机
- **空格键**：射击
- **回车键**：开始游戏/重新开始
- **ESC**：退出游戏/返回菜单

## 🚀 快速开始

### 系统要求
- Windows 10/11 (64位)
- Visual Studio 2019+ (包含C++编译器)
- CMake 3.16+
- vcpkg包管理器

### 安装步骤

1. **安装依赖工具**
   ```bash
   # 安装CMake
   winget install Kitware.CMake
   
   # 安装vcpkg
   cd C:\
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   ```

2. **安装游戏依赖库**
   ```bash
   vcpkg install sdl2 sdl2-image sdl2-ttf --triplet x64-windows
   ```

3. **编译游戏**
   ```bash
   mkdir build
   cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake -DCMAKE_BUILD_TYPE=Release
   cmake --build . --config Release
   ```

4. **运行游戏**
   ```bash
   .\Release\PlaneWar.exe
   ```

## 📁 项目结构

```
新飞机大战/
├── src/                    # 源代码目录
│   ├── main.cpp           # 主程序入口
│   ├── Game.h/cpp         # 游戏主类
│   ├── Player.h/cpp       # 玩家飞机类
│   ├── Enemy.h/cpp        # 敌机类
│   ├── Bullet.h/cpp       # 子弹类
│   ├── Background.h/cpp   # 背景类
│   ├── GameObject.h/cpp   # 游戏对象基类
│   └── Utils.h/cpp        # 工具函数类
├── CMakeLists.txt         # CMake构建文件
├── build.bat             # 构建脚本
├── run_game.bat          # 游戏运行脚本
├── 详细安装运行指南.txt   # 详细安装指南
├── 快速开始.txt          # 快速开始指南
├── 开发者指南.txt        # 开发者指南
└── README.md             # 项目说明
```

## 🛠️ 开发指南

### 修改游戏参数
- **飞机速度**：修改 `src/Player.cpp` 中的 `SPEED` 常量
- **子弹速度**：修改 `src/Bullet.h` 中的 `BULLET_SPEED` 常量
- **敌机生成频率**：修改 `src/Game.cpp` 中的 `ENEMY_SPAWN_INTERVAL` 常量

### 添加新功能
1. **新敌机类型**：在 `Enemy.h` 中添加新的 `EnemyType` 枚举
2. **新武器类型**：创建新的 `Bullet` 子类
3. **新游戏模式**：在 `Game.h` 中添加新的 `GameState`

### 编译和调试
```bash
# 编译Release版本
cmake --build . --config Release

# 编译Debug版本
cmake --build . --config Debug
```

## 🐛 常见问题

### 编译错误
- **"找不到SDL2"**：确保vcpkg正确安装并配置了工具链文件路径
- **"未定义类型"**：检查头文件包含是否正确
- **"无法解析的外部符号"**：检查库链接是否正确

### 运行时错误
- **"找不到DLL"**：将SDL2的DLL文件复制到可执行文件目录
- **中文显示异常**：确保系统安装了中文字体
- **游戏窗口不显示**：检查杀毒软件设置，尝试以管理员身份运行

## 📚 文档说明

- **详细安装运行指南.txt**：完整的安装和运行步骤
- **快速开始.txt**：5分钟快速安装指南
- **开发者指南.txt**：代码修改和扩展指南

## 🎨 技术特点

- **现代C++**：使用C++17标准
- **面向对象设计**：清晰的类层次结构
- **跨平台渲染**：基于SDL2的图形渲染
- **内存安全**：使用智能指针管理内存
- **可扩展架构**：易于添加新功能

## 🤝 贡献指南

欢迎提交Issue和Pull Request！

1. Fork本项目
2. 创建功能分支
3. 提交更改
4. 发起Pull Request

## 📄 许可证

本项目采用MIT许可证，详见LICENSE文件。

## 🙏 致谢

- SDL2开发团队
- vcpkg包管理器
- 所有贡献者

---

**祝您游戏愉快！** 🎮

如有问题，请查看相关文档或提交Issue。