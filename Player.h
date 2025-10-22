#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

enum class CombatStance { kMelee, kRanged };

class Player : public Entity {
public:
    Player(int start_x, int start_y, int health, int melee_damage, int ranged_damage);

    void switchStance();
    CombatStance getStance() const;
    bool isSlowed() const;
    void setSlowed(bool slowed);

private:
    CombatStance stance_;
    int melee_damage_;
    int ranged_damage_;
    bool is_slowed_ = false;
};

#endif