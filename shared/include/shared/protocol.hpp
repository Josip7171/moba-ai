#pragma once

namespace shared {

struct InputState {
    bool move_up {};
    bool move_down {};
    bool move_left {};
    bool move_right {};
    bool attack_pressed {};
    bool ability_pressed {};
    float aim_dir_x {};
    float aim_dir_y {};
};

}  // namespace shared
