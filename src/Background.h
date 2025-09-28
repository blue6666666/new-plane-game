#pragma once
#include <SDL2/SDL.h>
#include <vector>

struct Asteroid {
    float x, y;
    float size;
    float rotation;
    float rotationSpeed;
};

class Background {
public:
    Background();
    ~Background() = default;
    
    void update(float deltaTime);
    void render(SDL_Renderer* renderer);
    
private:
    std::vector<Asteroid> asteroids;
    float scrollSpeed = 50.0f;
    
    void createAsteroid();
    void renderAsteroid(SDL_Renderer* renderer, const Asteroid& asteroid);
};

