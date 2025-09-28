#include "Game.h"
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "飞机大战 - Plane War" << std::endl;
    std::cout << "正在初始化游戏..." << std::endl;
    
    Game game;
    
    if (!game.init()) {
        std::cerr << "游戏初始化失败！" << std::endl;
        return -1;
    }
    
    std::cout << "游戏初始化成功！" << std::endl;
    std::cout << "控制说明：" << std::endl;
    std::cout << "  WASD 或 方向键 - 移动" << std::endl;
    std::cout << "  空格键 - 射击" << std::endl;
    std::cout << "  ESC - 退出游戏" << std::endl;
    std::cout << "  回车键 - 开始游戏" << std::endl;
    
    game.run();
    
    std::cout << "游戏结束，感谢游玩！" << std::endl;
    return 0;
}

