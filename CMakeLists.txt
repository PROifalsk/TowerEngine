cmake_minimum_required(VERSION 3.14)

project("TowerEngine" VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ---------------------------------------------------------
# 1. Подключение SDL2 (оставляем автоматическим, он работает)
# ---------------------------------------------------------
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.x
)

set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL2)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1 # Актуальная стабильная версия
)

FetchContent_MakeAvailable(glm)

# ---------------------------------------------------------
# 2. Создание библиотеки движка
# ВАЖНО: add_library должен быть ПЕРЕД всеми командами target_*
# ---------------------------------------------------------
add_library(TowerEngine SHARED
    "thirdparty/glad/src/glad.c"

    "include/Api.h"
    "src/Api.cpp"

    "include/EngineInstance.h"
    "src/EngineInstance.cpp"

    "include/RenderCore.h"
 "src/RenderCore.cpp" "include/RegistrySystem.h" "src/RegistrySystem.cpp")

# ---------------------------------------------------------
# 3. Настройка цели TowerEngine (идет СТРОГО ПОСЛЕ add_library)
# ---------------------------------------------------------
target_compile_definitions(TowerEngine PRIVATE TOWERENGINE_BUILDING)

target_include_directories(TowerEngine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glad/include" # <-- Путь к ручному GLAD
    "${sdl2_SOURCE_DIR}/include"
)

# Линкуем только SDL. GLAD уже скомпилирован внутри TowerEngine благодаря glad.c выше.
target_link_libraries(TowerEngine PUBLIC 
    SDL2::SDL2-static 
    glm::glm
)