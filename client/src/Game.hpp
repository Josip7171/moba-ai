#pragma once

#include <SDL.h>
#include <vector>

#include "shared/types.hpp"

struct Projectile {
    shared::Vec2 position {};
    shared::Vec2 velocity {};
    float lifetime = 0.0f;
};

struct Target {
    shared::Vec2 position {};
    bool alive = true;
};

class Game {
public:
    bool init();
    void handle_events();
    void update(float dt);
    void render();
    void shutdown();

    bool is_running() const;

private:
    void reset_game_state();

    static constexpr int screen_width = 1280;
    static constexpr int screen_height = 720;
    static constexpr int player_width = 48;
    static constexpr int player_height = 48;
    static constexpr int projectile_width = 12;
    static constexpr int projectile_height = 12;
    static constexpr int target_width = 40;
    static constexpr int target_height = 40;
    static constexpr float aim_indicator_length = 64.0f;
    static constexpr float projectile_collision_radius = 6.0f;
    static constexpr float target_collision_radius = 20.0f;
    static constexpr float target_move_speed = 80.0f;
    static constexpr float player_collision_radius = 24.0f;
    static constexpr int player_contact_damage = 10;
    static constexpr float player_damage_cooldown_duration = 0.5f;

    bool running = false;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    shared::Vec2 starting_player_position {};
    shared::Vec2 player_position {};
    shared::Vec2 mouse_world_position {};
    shared::Vec2 aim_direction {1.0f, 0.0f};
    int max_player_health = shared::config::max_health;
    int current_player_health = shared::config::max_health;
    float dash_cooldown_remaining = 0.0f;
    float player_damage_cooldown_remaining = 0.0f;
    std::vector<Projectile> projectiles;
    std::vector<shared::Vec2> target_spawn_positions;
    std::vector<Target> targets;
};
