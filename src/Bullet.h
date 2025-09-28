#pragma once
#include "GameObject.h"

class Bullet : public GameObject {
public:
    Bullet(float x, float y, float velocityX, float velocityY, bool isPlayerBullet = true);
    ~Bullet() override = default;
    
    void update(float deltaTime) override;
    void render(SDL_Renderer* renderer) override;
    
    bool isPlayerBullet() const { return playerBullet; }
    
    static const float BULLET_SPEED;
    
private:
    bool playerBullet;
};
