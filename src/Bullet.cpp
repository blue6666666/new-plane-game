#include "Bullet.h"
#include <SDL2/SDL.h>

const float Bullet::BULLET_SPEED = 500.0f;

Bullet::Bullet(float x, float y, float velocityX, float velocityY, bool isPlayerBullet)
    : GameObject(x, y, 8, 12), playerBullet(isPlayerBullet) {
    this->velocityX = velocityX;
    this->velocityY = velocityY;
}

void Bullet::update(float deltaTime) {
    x += velocityX * deltaTime;
    y += velocityY * deltaTime;
    
    // 如果子弹超出屏幕边界，标记为非活跃
    if (y < -height || y > 600 + height || x < -width || x > 800 + width) {
        active = false;
    }
}

void Bullet::render(SDL_Renderer* renderer) {
    if (!active) return;
    
    // 设置子弹颜色（玩家子弹为橙色，敌机子弹为红色）
    if (playerBullet) {
        SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255); // 橙色
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // 红色
    }
    
    // 绘制子弹（简单的矩形）
    SDL_Rect bulletRect = getBounds();
    SDL_RenderFillRect(renderer, &bulletRect);
    
    // 绘制边框
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &bulletRect);
}

