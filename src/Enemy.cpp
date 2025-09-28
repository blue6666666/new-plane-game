#include "Enemy.h"
#include "Bullet.h"
#include <SDL2/SDL.h>
#include <random>

Enemy::Enemy(float x, float y, EnemyType type) 
    : GameObject(x, y, 0, 0), type(type) {
    
    // 根据敌机类型设置不同的属性
    switch (type) {
        case EnemyType::BASIC:
            width = 30;
            height = 25;
            health = 1;
            break;
        case EnemyType::BOSS:
            width = 80;
            height = 60;
            health = 10;
            break;
    }
}

void Enemy::update(float deltaTime) {
    // 向下移动
    y += MOVE_SPEED * deltaTime;
    
    // 更新射击冷却时间
    if (shootCooldown > 0) {
        shootCooldown -= deltaTime;
    }
    
    // 随机射击
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> dis(0.0, 1.0);
    
    if (shootCooldown <= 0 && dis(gen) < 0.01f) { // 1%概率每帧射击
        shoot();
    }
    
    // 更新子弹
    for (auto it = bullets.begin(); it != bullets.end();) {
        (*it)->update(deltaTime);
        if (!(*it)->active) {
            delete *it;
            it = bullets.erase(it);
        } else {
            ++it;
        }
    }
}

void Enemy::render(SDL_Renderer* renderer) {
    if (!active) return;
    
    // 设置敌机颜色
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    SDL_Rect enemyRect = getBounds();
    SDL_RenderFillRect(renderer, &enemyRect);
    
    // 绘制敌机轮廓
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &enemyRect);
    
    if (type == EnemyType::BASIC) {
        // 绘制基础敌机形状
        // 机身
        SDL_Rect body = {static_cast<int>(x + width/2 - 2), static_cast<int>(y + height/3), 4, static_cast<int>(height*2/3)};
        SDL_RenderFillRect(renderer, &body);
        
        // 机翼
        SDL_Rect leftWing = {static_cast<int>(x), static_cast<int>(y + height/2), static_cast<int>(width/2), 3};
        SDL_Rect rightWing = {static_cast<int>(x + width/2), static_cast<int>(y + height/2), static_cast<int>(width/2), 3};
        SDL_RenderFillRect(renderer, &leftWing);
        SDL_RenderFillRect(renderer, &rightWing);
        
        // 机头
        SDL_Rect nose = {static_cast<int>(x + width/2 - 1), static_cast<int>(y + height/3), 2, 6};
        SDL_RenderFillRect(renderer, &nose);
        
    } else if (type == EnemyType::BOSS) {
        // 绘制Boss敌机形状（更复杂）
        // 主体
        SDL_Rect mainBody = {static_cast<int>(x + width/4), static_cast<int>(y + height/4), static_cast<int>(width/2), static_cast<int>(height/2)};
        SDL_RenderFillRect(renderer, &mainBody);
        
        // 侧翼
        SDL_Rect leftWing = {static_cast<int>(x), static_cast<int>(y + height/3), static_cast<int>(width/4), static_cast<int>(height/3)};
        SDL_Rect rightWing = {static_cast<int>(x + 3*width/4), static_cast<int>(y + height/3), static_cast<int>(width/4), static_cast<int>(height/3)};
        SDL_RenderFillRect(renderer, &leftWing);
        SDL_RenderFillRect(renderer, &rightWing);
        
        // 机头
        SDL_Rect nose = {static_cast<int>(x + width/2 - 3), static_cast<int>(y), 6, static_cast<int>(height/4)};
        SDL_RenderFillRect(renderer, &nose);
    }
    
    // 渲染子弹
    for (auto bullet : bullets) {
        bullet->render(renderer);
    }
}

void Enemy::shoot() {
    if (shootCooldown <= 0) {
        // 在敌机前方创建子弹
        float bulletX = x + width / 2 - 4;
        float bulletY = y + height;
        bullets.push_back(new Bullet(bulletX, bulletY, 0, Bullet::BULLET_SPEED, false));
        shootCooldown = SHOOT_INTERVAL;
    }
}

void Enemy::takeDamage(int damage) {
    health -= damage;
    if (health <= 0) {
        active = false;
    }
}

int Enemy::getScoreValue() const {
    switch (type) {
        case EnemyType::BASIC:
            return 10;
        case EnemyType::BOSS:
            return 100;
        default:
            return 0;
    }
}

