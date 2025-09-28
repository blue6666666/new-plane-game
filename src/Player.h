#pragma once
#include "GameObject.h"
#include <vector>

class Bullet;

class Player : public GameObject {
public:
    Player(float x, float y);
    ~Player() override = default;
    
    void update(float deltaTime) override;
    void render(SDL_Renderer* renderer) override;
    
    // 处理输入
    void handleInput(const Uint8* keystate, float deltaTime);
    
    // 射击
    void shoot();
    
    // 获取子弹列表
    std::vector<Bullet*>& getBullets() { return bullets; }
    
    // 生命值
    int getLives() const { return lives; }
    void loseLife() { lives--; }
    bool isAlive() const { return lives > 0; }
    
    // 得分
    int getScore() const { return score; }
    void addScore(int points) { score += points; }
    
private:
    std::vector<Bullet*> bullets;
    int lives = 3;
    int score = 0;
    float shootCooldown = 0.0f;
    const float SHOOT_INTERVAL = 0.2f; // 射击间隔（秒）
    const float SPEED = 300.0f; // 移动速度
};

