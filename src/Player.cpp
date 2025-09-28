#include "Player.h"
#include "Bullet.h"
#include <SDL2/SDL.h>

Player::Player(float x, float y) : GameObject(x, y, 40, 30) {
    // 玩家飞机初始位置在屏幕底部中央
}

void Player::update(float deltaTime) {
    // 更新射击冷却时间
    if (shootCooldown > 0) {
        shootCooldown -= deltaTime;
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

void Player::render(SDL_Renderer* renderer) {
    if (!active) return;
    
    // 设置玩家飞机颜色（黑色边框，浅灰色填充）
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    SDL_Rect playerRect = getBounds();
    SDL_RenderFillRect(renderer, &playerRect);
    
    // 绘制玩家飞机轮廓（黑色）
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &playerRect);
    
    // 绘制玩家飞机的简单形状
    // 机身
    SDL_Rect body = {static_cast<int>(x + width/2 - 2), static_cast<int>(y), 4, static_cast<int>(height)};
    SDL_RenderFillRect(renderer, &body);
    
    // 机翼
    SDL_Rect leftWing = {static_cast<int>(x), static_cast<int>(y + height/3), static_cast<int>(width/2), 4};
    SDL_Rect rightWing = {static_cast<int>(x + width/2), static_cast<int>(y + height/3), static_cast<int>(width/2), 4};
    SDL_RenderFillRect(renderer, &leftWing);
    SDL_RenderFillRect(renderer, &rightWing);
    
    // 机头
    SDL_Rect nose = {static_cast<int>(x + width/2 - 1), static_cast<int>(y), 2, 6};
    SDL_RenderFillRect(renderer, &nose);
    
    // 渲染子弹
    for (auto bullet : bullets) {
        bullet->render(renderer);
    }
}

void Player::handleInput(const Uint8* keystate, float deltaTime) {
    // 移动控制
    if (keystate[SDL_SCANCODE_W] || keystate[SDL_SCANCODE_UP]) {
        y -= SPEED * deltaTime;
    }
    if (keystate[SDL_SCANCODE_S] || keystate[SDL_SCANCODE_DOWN]) {
        y += SPEED * deltaTime;
    }
    if (keystate[SDL_SCANCODE_A] || keystate[SDL_SCANCODE_LEFT]) {
        x -= SPEED * deltaTime;
    }
    if (keystate[SDL_SCANCODE_D] || keystate[SDL_SCANCODE_RIGHT]) {
        x += SPEED * deltaTime;
    }
    
    // 边界检查
    if (x < 0) x = 0;
    if (x + width > 800) x = 800 - width;
    if (y < 0) y = 0;
    if (y + height > 600) y = 600 - height;
    
    // 射击控制
    if ((keystate[SDL_SCANCODE_SPACE]) && shootCooldown <= 0) {
        shoot();
    }
}

void Player::shoot() {
    if (shootCooldown <= 0) {
        // 在玩家飞机前方创建子弹
        float bulletX = x + width / 2 - 4; // 居中
        float bulletY = y - 12; // 在飞机前方
        bullets.push_back(new Bullet(bulletX, bulletY, 0, -Bullet::BULLET_SPEED, true));
        shootCooldown = SHOOT_INTERVAL;
    }
}

