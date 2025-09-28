#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

class Utils {
public:
    // 初始化SDL
    static bool initSDL();
    
    // 清理SDL
    static void cleanupSDL();
    
    // 加载字体
    static TTF_Font* loadFont(const std::string& path, int size);
    
    // 渲染文本
    static void renderText(SDL_Renderer* renderer, TTF_Font* font, 
                          const std::string& text, int x, int y, 
                          SDL_Color color = {0, 0, 0, 255});
    
    // 渲染中文文本
    static void renderChineseText(SDL_Renderer* renderer, TTF_Font* font,
                                 const std::string& text, int x, int y,
                                 SDL_Color color = {0, 0, 0, 255});
};

