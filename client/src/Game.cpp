#include "Game.hpp"

#include "shared/config.hpp"

#include <cmath>
#include <iostream>

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "Failed to initialize SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow(
        "moba-ai client",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screen_width,
        screen_height,
        SDL_WINDOW_SHOWN
    );

    if (window == nullptr) {
        std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (renderer == nullptr) {
        std::cerr << "Failed to create renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }

    player_position = {
        shared::config::world_width * 0.5f,
        shared::config::world_height * 0.5f
    };

    running = true;
    return true;
}

void Game::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
        }
    }
}

void Game::update(float dt) {
    float move_x = 0.0f;
    float move_y = 0.0f;

    const bool* keyboard_state = SDL_GetKeyboardState(nullptr);
    if (keyboard_state[SDL_SCANCODE_W]) {
        move_y -= 1.0f;
    }
    if (keyboard_state[SDL_SCANCODE_S]) {
        move_y += 1.0f;
    }
    if (keyboard_state[SDL_SCANCODE_A]) {
        move_x -= 1.0f;
    }
    if (keyboard_state[SDL_SCANCODE_D]) {
        move_x += 1.0f;
    }

    const float length = std::sqrt((move_x * move_x) + (move_y * move_y));
    if (length > 0.0f) {
        move_x /= length;
        move_y /= length;
    }

    player_position.x += move_x * shared::config::move_speed * dt;
    player_position.y += move_y * shared::config::move_speed * dt;

    const shared::Vec2 camera_position = player_position;

    int mouse_screen_x = 0;
    int mouse_screen_y = 0;
    SDL_GetMouseState(&mouse_screen_x, &mouse_screen_y);

    mouse_world_position.x = camera_position.x + static_cast<float>(mouse_screen_x) - (screen_width * 0.5f);
    mouse_world_position.y = camera_position.y + static_cast<float>(mouse_screen_y) - (screen_height * 0.5f);

    aim_direction.x = mouse_world_position.x - player_position.x;
    aim_direction.y = mouse_world_position.y - player_position.y;

    const float aim_length = std::sqrt(
        (aim_direction.x * aim_direction.x) + (aim_direction.y * aim_direction.y)
    );
    if (aim_length > 0.0f) {
        aim_direction.x /= aim_length;
        aim_direction.y /= aim_length;
    }
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 18, 18, 24, 255);
    SDL_RenderClear(renderer);

    const shared::Vec2 camera_position = player_position;
    const float player_screen_x = player_position.x - camera_position.x + (screen_width * 0.5f);
    const float player_screen_y = player_position.y - camera_position.y + (screen_height * 0.5f);

    const SDL_Rect player_rect{
        static_cast<int>(player_screen_x - (player_width * 0.5f)),
        static_cast<int>(player_screen_y - (player_height * 0.5f)),
        player_width,
        player_height
    };

    SDL_SetRenderDrawColor(renderer, 80, 200, 120, 255);
    SDL_RenderFillRect(renderer, &player_rect);

    SDL_SetRenderDrawColor(renderer, 240, 240, 120, 255);
    SDL_RenderDrawLine(
        renderer,
        static_cast<int>(player_screen_x),
        static_cast<int>(player_screen_y),
        static_cast<int>(player_screen_x + (aim_direction.x * aim_indicator_length)),
        static_cast<int>(player_screen_y + (aim_direction.y * aim_indicator_length))
    );

    SDL_RenderPresent(renderer);
}

void Game::shutdown() {
    running = false;

    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if (window != nullptr) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();
}

bool Game::is_running() const {
    return running;
}
