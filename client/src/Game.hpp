#pragma once

#include <SDL.h>

#include "shared/types.hpp"

class Game {
public:
    bool init();
    void handle_events();
    void update(float dt);
    void render();
    void shutdown();

    bool is_running() const;

private:
    static constexpr int screen_width = 1280;
    static constexpr int screen_height = 720;
    static constexpr int player_width = 48;
    static constexpr int player_height = 48;

    bool running = false;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    shared::Vec2 player_position {};
};
