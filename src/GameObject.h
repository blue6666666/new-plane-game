#pragma once
#include <SDL2/SDL.h>

class GameObject {
public:
    GameObject(float x, float y, float width, float height);
    virtual ~GameObject() = default;
    
    // 更新游戏对象状态
    virtual void update(float deltaTime) = 0;
    
    // 渲染游戏对象
    virtual void render(SDL_Renderer* renderer) = 0;
    
    // 检查碰撞
    bool checkCollision(const GameObject& other) const;
    
    // 获取边界框
    SDL_Rect getBounds() const;
    
    // 位置和大小
    float x, y, width, height;
    
    // 是否活跃
    bool active = true;
    
    // 速度
    float velocityX = 0.0f;
    float velocityY = 0.0f;
};

