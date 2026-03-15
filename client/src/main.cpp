#include "Game.hpp"

int main() {
    Game game;

    if (!game.init()) {
        return 1;
    }

    while (game.is_running()) {
        game.handle_events();
        game.update(0.0f);
        game.render();
    }

    game.shutdown();
    return 0;
}
