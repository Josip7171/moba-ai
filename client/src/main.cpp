#include "Game.hpp"

#include <SDL.h>
#include <cstdint>

int main() {
    Game game;

    if (!game.init()) {
        return 1;
    }

    std::uint64_t previous_ticks = SDL_GetTicks64();
    while (game.is_running()) {
        const std::uint64_t current_ticks = SDL_GetTicks64();
        const float dt = static_cast<float>(current_ticks - previous_ticks) / 1000.0f;
        previous_ticks = current_ticks;

        game.handle_events();
        game.update(dt);
        game.render();
    }

    game.shutdown();
    return 0;
}
