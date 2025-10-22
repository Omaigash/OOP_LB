#ifndef ENTITY_H
#define ENTITY_H

#include "Point.h"

class Entity {
public:
    Entity(int start_x, int start_y, int health, int damage);
    virtual ~Entity() = default;

    Point getPosition() const;
    void setPosition(int new_x, int new_y);
    int getHealth() const;
    void takeDamage(int amount);
    int getDamage() const;
    bool isAlive() const;

protected:
    Point position_;
    int health_;
    int damage_;
};

#endif