#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Background.h"
#include "Utils.h"

class Game {
public:
    Game();
    ~Game();
    
    // 初始化游戏
    bool init();
    
    // 运行游戏主循环
    void run();
    
    // 清理资源
    void cleanup();
    
private:
    // 游戏状态
    enum class GameState {
        MENU,
        PLAYING,
        GAME_OVER
    };
    
    // 游戏窗口和渲染器
    SDL_Window* window;
    SDL_Renderer* renderer;
    
    // 游戏对象
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::unique_ptr<Background> background;
    
    // 字体
    TTF_Font* font;
    TTF_Font* chineseFont;
    
    // 游戏状态
    GameState gameState;
    bool running;
    Uint32 lastTime;
    
    // 敌机生成
    float enemySpawnTimer;
    const float ENEMY_SPAWN_INTERVAL = 2.0f;
    
    // 游戏常量
    static const int WINDOW_WIDTH = 800;
    static const int WINDOW_HEIGHT = 600;
    
    // 游戏循环方法
    void handleEvents();
    void update(float deltaTime);
    void render();
    
    // 游戏逻辑方法
    void spawnEnemy();
    void checkCollisions();
    void updateEnemies(float deltaTime);
    void renderUI();
    void renderMenu();
    void renderGameOver();
    
    // 碰撞检测
    void checkPlayerEnemyCollisions();
    void checkBulletCollisions();
};

