cmake_minimum_required(VERSION 3.16)
project(PlaneWar)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找SDL2库
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)

# 包含目录
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(${SDL2_IMAGE_INCLUDE_DIRS})
include_directories(${SDL2_TTF_INCLUDE_DIRS})

# 添加可执行文件
add_executable(PlaneWar
    src/main.cpp
    src/Game.cpp
    src/Game.h
    src/Player.cpp
    src/Player.h
    src/Enemy.cpp
    src/Enemy.h
    src/Bullet.cpp
    src/Bullet.h
    src/Background.cpp
    src/Background.h
    src/GameObject.cpp
    src/GameObject.h
    src/Utils.cpp
    src/Utils.h
)

# 链接库
target_link_libraries(PlaneWar 
    $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
    $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
    $<IF:$<TARGET_EXISTS:SDL2_image::SDL2_image>,SDL2_image::SDL2_image,SDL2_image::SDL2_image-static>
    $<IF:$<TARGET_EXISTS:SDL2_ttf::SDL2_ttf>,SDL2_ttf::SDL2_ttf,SDL2_ttf::SDL2_ttf-static>
)

# Windows特定设置
if(WIN32)
    target_link_libraries(PlaneWar gdi32 user32)
endif()

