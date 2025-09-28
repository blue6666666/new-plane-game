#include "GameObject.h"

GameObject::GameObject(float x, float y, float width, float height)
    : x(x), y(y), width(width), height(height) {
}

bool GameObject::checkCollision(const GameObject& other) const {
    return (x < other.x + other.width &&
            x + width > other.x &&
            y < other.y + other.height &&
            y + height > other.y);
}

SDL_Rect GameObject::getBounds() const {
    return {
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(width),
        static_cast<int>(height)
    };
}

