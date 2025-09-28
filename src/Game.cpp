#include "Game.h"
#include "Bullet.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <random>

Game::Game() : window(nullptr), renderer(nullptr), font(nullptr), chineseFont(nullptr),
               gameState(GameState::MENU), running(false), lastTime(0), enemySpawnTimer(0) {
}

Game::~Game() {
    cleanup();
}

bool Game::init() {
    // 初始化SDL
    if (!Utils::initSDL()) {
        return false;
    }
    
    // 创建窗口
    window = SDL_CreateWindow("飞机大战 - Plane War",
                              SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              WINDOW_WIDTH, WINDOW_HEIGHT,
                              SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // 创建渲染器
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // 加载字体（使用系统默认字体）
    font = Utils::loadFont("C:/Windows/Fonts/arial.ttf", 24);
    chineseFont = Utils::loadFont("C:/Windows/Fonts/simsun.ttc", 32);
    
    // 初始化游戏对象
    player = std::make_unique<Player>(WINDOW_WIDTH / 2 - 20, WINDOW_HEIGHT - 50);
    background = std::make_unique<Background>();
    
    running = true;
    lastTime = SDL_GetTicks();
    
    return true;
}

void Game::run() {
    while (running) {
        Uint32 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;
        
        handleEvents();
        update(deltaTime);
        render();
        
        // 控制帧率
        SDL_Delay(16); // 约60FPS
    }
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;
                
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym) {
                    case SDL_KeyCode::SDLK_ESCAPE:
                        if (gameState == GameState::PLAYING) {
                            gameState = GameState::MENU;
                        } else {
                            running = false;
                        }
                        break;
                        
                    case SDL_KeyCode::SDLK_RETURN:
                    case SDL_KeyCode::SDLK_SPACE:
                        if (gameState == GameState::MENU) {
                            gameState = GameState::PLAYING;
                            // 重置游戏
                            player = std::make_unique<Player>(WINDOW_WIDTH / 2 - 20, WINDOW_HEIGHT - 50);
                            enemies.clear();
                            enemySpawnTimer = 0;
                        } else if (gameState == GameState::GAME_OVER) {
                            gameState = GameState::MENU;
                        }
                        break;
                }
                break;
        }
    }
}

void Game::update(float deltaTime) {
    if (gameState != GameState::PLAYING) return;
    
    // 更新玩家
    const Uint8* keystate = SDL_GetKeyboardState(nullptr);
    player->handleInput(keystate, deltaTime);
    player->update(deltaTime);
    
    // 检查玩家是否死亡
    if (!player->isAlive()) {
        gameState = GameState::GAME_OVER;
        return;
    }
    
    // 生成敌机
    enemySpawnTimer += deltaTime;
    if (enemySpawnTimer >= ENEMY_SPAWN_INTERVAL) {
        spawnEnemy();
        enemySpawnTimer = 0;
    }
    
    // 更新敌机
    updateEnemies(deltaTime);
    
    // 更新背景
    background->update(deltaTime);
    
    // 检查碰撞
    checkCollisions();
}

void Game::render() {
    // 清屏
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    // 渲染背景
    background->render(renderer);
    
    if (gameState == GameState::MENU) {
        renderMenu();
    } else if (gameState == GameState::PLAYING) {
        // 渲染游戏对象
        player->render(renderer);
        for (const auto& enemy : enemies) {
            enemy->render(renderer);
        }
        
        // 渲染UI
        renderUI();
    } else if (gameState == GameState::GAME_OVER) {
        renderGameOver();
    }
    
    // 更新屏幕
    SDL_RenderPresent(renderer);
}

void Game::spawnEnemy() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> dis(0.0, 1.0);
    static std::uniform_real_distribution<> xDis(50.0, WINDOW_WIDTH - 50.0);
    
    // 90%概率生成基础敌机，10%概率生成Boss
    EnemyType type = (dis(gen) < 0.9f) ? EnemyType::BASIC : EnemyType::BOSS;
    float x = xDis(gen);
    float y = -50; // 从屏幕顶部开始
    
    enemies.push_back(std::make_unique<Enemy>(x, y, type));
}

void Game::updateEnemies(float deltaTime) {
    for (auto it = enemies.begin(); it != enemies.end();) {
        (*it)->update(deltaTime);
        
        // 移除超出屏幕的敌机
        if ((*it)->y > WINDOW_HEIGHT + 50) {
            it = enemies.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::checkCollisions() {
    checkPlayerEnemyCollisions();
    checkBulletCollisions();
}

void Game::checkPlayerEnemyCollisions() {
    for (const auto& enemy : enemies) {
        if (enemy->active && player->checkCollision(*enemy)) {
            player->loseLife();
            enemy->active = false;
        }
    }
}

void Game::checkBulletCollisions() {
    // 检查玩家子弹与敌机的碰撞
    for (auto& bullet : player->getBullets()) {
        if (!bullet->active) continue;
        
        for (auto& enemy : enemies) {
            if (enemy->active && bullet->checkCollision(*enemy)) {
                bullet->active = false;
                enemy->takeDamage(1);
                if (enemy->isDead()) {
                    player->addScore(enemy->getScoreValue());
                }
            }
        }
    }
    
    // 检查敌机子弹与玩家的碰撞
    for (auto& enemy : enemies) {
        for (auto& bullet : enemy->getBullets()) {
            if (!bullet->active) continue;
            
            if (bullet->checkCollision(*player)) {
                bullet->active = false;
                player->loseLife();
            }
        }
    }
    
    // 检查玩家子弹与敌机子弹的碰撞
    for (auto& playerBullet : player->getBullets()) {
        if (!playerBullet->active) continue;
        
        for (auto& enemy : enemies) {
            for (auto& enemyBullet : enemy->getBullets()) {
                if (!enemyBullet->active) continue;
                
                // 如果玩家子弹与敌机子弹碰撞，两者都消失
                if (playerBullet->checkCollision(*enemyBullet)) {
                    playerBullet->active = false;
                    enemyBullet->active = false;
                }
            }
        }
    }
}

void Game::renderUI() {
    // 渲染分数
    std::string scoreText = "Score: " + std::to_string(player->getScore());
    Utils::renderText(renderer, font, scoreText, 10, 10, {255, 255, 255, 255});
    
    // 渲染生命值
    std::string livesText = "Lives: " + std::to_string(player->getLives());
    Utils::renderText(renderer, font, livesText, 10, 40, {255, 255, 255, 255});
}

void Game::renderMenu() {
    // 渲染标题
    Utils::renderChineseText(renderer, chineseFont, "大一C语言必做", 
                            WINDOW_WIDTH/2 - 150, WINDOW_HEIGHT/2 - 100, 
                            {0, 0, 0, 255});
    Utils::renderChineseText(renderer, chineseFont, "飞机大战", 
                            WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 50, 
                            {0, 0, 0, 255});
    
    // 渲染控制说明
    Utils::renderText(renderer, font, "Press ENTER or SPACE to start", 
                     WINDOW_WIDTH/2 - 150, WINDOW_HEIGHT/2 + 50, 
                     {255, 255, 255, 255});
    Utils::renderText(renderer, font, "WASD or Arrow Keys to move", 
                     WINDOW_WIDTH/2 - 120, WINDOW_HEIGHT/2 + 80, 
                     {255, 255, 255, 255});
    Utils::renderText(renderer, font, "SPACE to shoot", 
                     WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 + 110, 
                     {255, 255, 255, 255});
    Utils::renderText(renderer, font, "ESC to quit", 
                     WINDOW_WIDTH/2 - 60, WINDOW_HEIGHT/2 + 140, 
                     {255, 255, 255, 255});
}

void Game::renderGameOver() {
    // 渲染游戏结束信息
    Utils::renderChineseText(renderer, chineseFont, "游戏结束", 
                            WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 - 50, 
                            {255, 0, 0, 255});
    
    std::string finalScore = "Final Score: " + std::to_string(player->getScore());
    Utils::renderText(renderer, font, finalScore, 
                     WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2, 
                     {255, 255, 255, 255});
    
    Utils::renderText(renderer, font, "Press ENTER to restart", 
                     WINDOW_WIDTH/2 - 120, WINDOW_HEIGHT/2 + 50, 
                     {255, 255, 255, 255});
}

void Game::cleanup() {
    if (chineseFont) {
        TTF_CloseFont(chineseFont);
        chineseFont = nullptr;
    }
    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    
    Utils::cleanupSDL();
}

