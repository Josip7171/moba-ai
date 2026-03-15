#pragma once

#include <SDL.h>

class Game {
public:
    bool init();
    void handle_events();
    void update(float dt);
    void render();
    void shutdown();

    bool is_running() const;

private:
    bool running = false;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
};
