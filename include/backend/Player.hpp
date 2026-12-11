#pragma once

#include "Hand.hpp"
#include "constants.hpp"
#include "types.hpp"

namespace backend {

struct Player : Hand {
    int balance_{START_BALANCE};
    int bet_{0};
    PlayerStates state_ = PlayerStates::None;
    bool can_bet(int amount) const {
        return balance_ >= static_cast<int>(amount);
    }
    bool can_bet_minimum() const { return can_bet(MIN_BET); }
    bool is_in_round() const { return bet_ > 0; }
    bool can_hit() const { return (!is_bust() && get_total() != 21); }
};

} // namespace backend
