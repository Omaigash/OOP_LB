#include "Player.h"

Player::Player(int start_x, int start_y, int health, int melee_damage, int ranged_damage)
    : Entity(start_x, start_y, health, melee_damage),
      stance_(CombatStance::kMelee),
      melee_damage_(melee_damage),
      ranged_damage_(ranged_damage) {}

void Player::switchStance() {
    if (stance_ == CombatStance::kMelee) {
        stance_ = CombatStance::kRanged;
        damage_ = ranged_damage_;
    } else {
        stance_ = CombatStance::kMelee;
        damage_ = melee_damage_;
    }
}

CombatStance Player::getStance() const {
    return stance_;
}

bool Player::isSlowed() const {
    return is_slowed_;
}

void Player::setSlowed(bool slowed) {
    is_slowed_ = slowed;
}