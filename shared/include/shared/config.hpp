#pragma once

#include <cstdint>

namespace shared::config {

inline constexpr int server_tick_rate = 60;
inline constexpr float world_width = 5000.0f;
inline constexpr float world_height = 5000.0f;
inline constexpr int max_health = 100;
inline constexpr float move_speed = 250.0f;
inline constexpr int attack_damage = 10;
inline constexpr float attack_cooldown = 0.5f;
inline constexpr float projectile_speed = 600.0f;
inline constexpr float projectile_lifetime = 2.0f;
inline constexpr float dash_distance = 300.0f;
inline constexpr float dash_speed = 900.0f;
inline constexpr float dash_cooldown = 4.0f;
inline constexpr std::uint16_t server_port = 7777;

}  // namespace shared::config
