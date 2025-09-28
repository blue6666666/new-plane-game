#include "Background.h"
#include <SDL2/SDL.h>
#include <random>
#include <cmath>

Background::Background() {
    // 创建初始小行星
    for (int i = 0; i < 8; ++i) {
        createAsteroid();
    }
}

void Background::update(float deltaTime) {
    // 更新小行星位置
    for (auto& asteroid : asteroids) {
        asteroid.y += scrollSpeed * deltaTime;
        asteroid.rotation += asteroid.rotationSpeed * deltaTime;
        
        // 如果小行星超出屏幕底部，重新定位到顶部
        if (asteroid.y > 600 + asteroid.size) {
            asteroid.y = -asteroid.size;
            asteroid.x = static_cast<float>(rand() % 800);
        }
    }
    
    // 随机添加新的小行星
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> dis(0.0, 1.0);
    
    if (dis(gen) < 0.005f) { // 0.5%概率每帧添加新小行星
        createAsteroid();
    }
}

void Background::render(SDL_Renderer* renderer) {
    // 设置背景颜色（浅灰色）
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_RenderClear(renderer);
    
    // 渲染小行星
    for (const auto& asteroid : asteroids) {
        renderAsteroid(renderer, asteroid);
    }
}

void Background::createAsteroid() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> sizeDis(20.0, 60.0);
    static std::uniform_real_distribution<> xDis(0.0, 800.0);
    static std::uniform_real_distribution<> rotDis(-180.0, 180.0);
    static std::uniform_real_distribution<> rotSpeedDis(-90.0, 90.0);
    
    Asteroid asteroid;
    asteroid.x = xDis(gen);
    asteroid.y = -sizeDis(gen); // 从屏幕顶部开始
    asteroid.size = sizeDis(gen);
    asteroid.rotation = rotDis(gen);
    asteroid.rotationSpeed = rotSpeedDis(gen);
    
    asteroids.push_back(asteroid);
}

void Background::renderAsteroid(SDL_Renderer* renderer, const Asteroid& asteroid) {
    // 设置小行星颜色（浅灰色填充，黑色边框）
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    
    // 简化的多边形小行星绘制
    int centerX = static_cast<int>(asteroid.x + asteroid.size / 2);
    int centerY = static_cast<int>(asteroid.y + asteroid.size / 2);
    int radius = static_cast<int>(asteroid.size / 2);
    
    // 绘制不规则的多边形来模拟小行星
    std::vector<SDL_Point> points;
    int numPoints = 8;
    
    for (int i = 0; i < numPoints; ++i) {
        float angle = (2.0f * M_PI * i / numPoints) + (asteroid.rotation * M_PI / 180.0f);
        float variation = 0.7f + 0.3f * sin(angle * 3.0f); // 添加不规则性
        int x = centerX + static_cast<int>(radius * cos(angle) * variation);
        int y = centerY + static_cast<int>(radius * sin(angle) * variation);
        points.push_back({x, y});
    }
    
    // 填充多边形
    if (points.size() >= 3) {
        SDL_RenderDrawLines(renderer, points.data(), static_cast<int>(points.size()));
        SDL_RenderDrawLine(renderer, points.back().x, points.back().y, points.front().x, points.front().y);
    }
    
    // 绘制一些内部细节线条
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (size_t i = 0; i < points.size(); i += 2) {
        if (i + 1 < points.size()) {
            SDL_RenderDrawLine(renderer, 
                points[i].x, points[i].y, 
                points[i + 1].x, points[i + 1].y);
        }
    }
}

