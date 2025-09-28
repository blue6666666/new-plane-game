#pragma once
#include "GameObject.h"
#include <vector>

class Bullet;

enum class EnemyType {
    BASIC,
    BOSS
};

class Enemy : public GameObject {
public:
    Enemy(float x, float y, EnemyType type = EnemyType::BASIC);
    ~Enemy() override = default;
    
    void update(float deltaTime) override;
    void render(SDL_Renderer* renderer) override;
    
    // 射击
    void shoot();
    
    // 获取子弹列表
    std::vector<Bullet*>& getBullets() { return bullets; }
    
    // 敌机类型
    EnemyType getType() const { return type; }
    
    // 生命值
    int getHealth() const { return health; }
    void takeDamage(int damage);
    bool isDead() const { return health <= 0; }
    
    // 得分值
    int getScoreValue() const;
    
private:
    EnemyType type;
    std::vector<Bullet*> bullets;
    int health;
    float shootCooldown = 0.0f;
    const float SHOOT_INTERVAL = 1.0f; // 敌机射击间隔
    const float MOVE_SPEED = 100.0f; // 移动速度
};

