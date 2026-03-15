#include "Game.hpp"

#include "shared/config.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

void Game::reset_game_state() {
    player_position = starting_player_position;
    current_player_health = max_player_health;
    dash_cooldown_remaining = 0.0f;
    player_damage_cooldown_remaining = 0.0f;
    projectiles.clear();

    targets.clear();
    for (const shared::Vec2& spawn_position : target_spawn_positions) {
        targets.push_back({spawn_position, true});
    }
}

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

    starting_player_position = {
        shared::config::world_width * 0.5f,
        shared::config::world_height * 0.5f
    };

    target_spawn_positions = {
        {starting_player_position.x + 220.0f, starting_player_position.y - 120.0f},
        {starting_player_position.x - 260.0f, starting_player_position.y + 80.0f},
        {starting_player_position.x + 120.0f, starting_player_position.y + 260.0f}
    };

    reset_game_state();

    running = true;
    return true;
}

void Game::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
        }

        if (
            event.type == SDL_KEYDOWN &&
            event.key.keysym.scancode == SDL_SCANCODE_SPACE &&
            event.key.repeat == 0 &&
            dash_cooldown_remaining <= 0.0f
        ) {
            player_position.x += aim_direction.x * shared::config::dash_distance;
            player_position.y += aim_direction.y * shared::config::dash_distance;
            dash_cooldown_remaining = shared::config::dash_cooldown;
        }

        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            projectiles.push_back({
                player_position,
                {
                    aim_direction.x * shared::config::projectile_speed,
                    aim_direction.y * shared::config::projectile_speed
                },
                shared::config::projectile_lifetime
            });
        }
    }
}

void Game::update(float dt) {
    if (dash_cooldown_remaining > 0.0f) {
        dash_cooldown_remaining -= dt;
        if (dash_cooldown_remaining < 0.0f) {
            dash_cooldown_remaining = 0.0f;
        }
    }

    if (player_damage_cooldown_remaining > 0.0f) {
        player_damage_cooldown_remaining -= dt;
        if (player_damage_cooldown_remaining < 0.0f) {
            player_damage_cooldown_remaining = 0.0f;
        }
    }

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

    for (Target& target : targets) {
        if (!target.alive) {
            continue;
        }

        float target_dir_x = player_position.x - target.position.x;
        float target_dir_y = player_position.y - target.position.y;
        const float target_dir_length = std::sqrt(
            (target_dir_x * target_dir_x) + (target_dir_y * target_dir_y)
        );

        if (target_dir_length > 0.0f) {
            target_dir_x /= target_dir_length;
            target_dir_y /= target_dir_length;

            target.position.x += target_dir_x * target_move_speed * dt;
            target.position.y += target_dir_y * target_move_speed * dt;
        }
    }

    if (player_damage_cooldown_remaining <= 0.0f) {
        for (const Target& target : targets) {
            if (!target.alive) {
                continue;
            }

            const float delta_x = player_position.x - target.position.x;
            const float delta_y = player_position.y - target.position.y;
            const float collision_distance = player_collision_radius + target_collision_radius;
            const float distance_squared = (delta_x * delta_x) + (delta_y * delta_y);

            if (distance_squared <= collision_distance * collision_distance) {
                current_player_health -= player_contact_damage;
                if (current_player_health < 0) {
                    current_player_health = 0;
                }

                player_damage_cooldown_remaining = player_damage_cooldown_duration;
                break;
            }
        }
    }

    for (Projectile& projectile : projectiles) {
        projectile.position.x += projectile.velocity.x * dt;
        projectile.position.y += projectile.velocity.y * dt;
        projectile.lifetime -= dt;

        for (Target& target : targets) {
            if (!target.alive) {
                continue;
            }

            const float delta_x = projectile.position.x - target.position.x;
            const float delta_y = projectile.position.y - target.position.y;
            const float collision_distance = projectile_collision_radius + target_collision_radius;
            const float distance_squared = (delta_x * delta_x) + (delta_y * delta_y);

            if (distance_squared <= collision_distance * collision_distance) {
                target.alive = false;
                projectile.lifetime = 0.0f;
                break;
            }
        }
    }

    projectiles.erase(
        std::remove_if(
            projectiles.begin(),
            projectiles.end(),
            [](const Projectile& projectile) {
                return projectile.lifetime <= 0.0f;
            }
        ),
        projectiles.end()
    );

    if (current_player_health <= 0) {
        reset_game_state();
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

    SDL_SetRenderDrawColor(renderer, 200, 80, 80, 255);
    for (const Target& target : targets) {
        if (!target.alive) {
            continue;
        }

        const SDL_Rect target_rect{
            static_cast<int>(target.position.x - camera_position.x + (screen_width * 0.5f) - (target_width * 0.5f)),
            static_cast<int>(target.position.y - camera_position.y + (screen_height * 0.5f) - (target_height * 0.5f)),
            target_width,
            target_height
        };

        SDL_RenderFillRect(renderer, &target_rect);
    }

    SDL_SetRenderDrawColor(renderer, 255, 140, 80, 255);
    for (const Projectile& projectile : projectiles) {
        const SDL_Rect projectile_rect{
            static_cast<int>(projectile.position.x - camera_position.x + (screen_width * 0.5f) - (projectile_width * 0.5f)),
            static_cast<int>(projectile.position.y - camera_position.y + (screen_height * 0.5f) - (projectile_height * 0.5f)),
            projectile_width,
            projectile_height
        };

        SDL_RenderFillRect(renderer, &projectile_rect);
    }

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
