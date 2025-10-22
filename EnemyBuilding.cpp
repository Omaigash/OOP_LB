#include "EnemyBuilding.h"

EnemyBuilding::EnemyBuilding(int x, int y, int spawn_rate)
    : spawn_rate_(spawn_rate), turns_until_spawn_(spawn_rate) {
    position_.x = x;
    position_.y = y;
}

Point EnemyBuilding::getPosition() const {
    return position_;
}

bool EnemyBuilding::shouldSpawn() {
    if (turns_until_spawn_ <= 0) {
        turns_until_spawn_ = spawn_rate_;
        return true;
    }
    return false;
}

void EnemyBuilding::tick() {
    if (turns_until_spawn_ > 0) {
        turns_until_spawn_--;
    }
}