#ifndef ENEMY_BUILDING_H
#define ENEMY_BUILDING_H

#include "Point.h"

class EnemyBuilding {
public:
    EnemyBuilding(int x, int y, int spawn_rate);

    Point getPosition() const;
    bool shouldSpawn();
    void tick();

private:
    Point position_;
    const int spawn_rate_;
    int turns_until_spawn_;
};

#endif