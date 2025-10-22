#ifndef FIELD_H
#define FIELD_H

#include <vector>
#include <memory>
#include <iostream>

#include "Cell.h"
#include "Player.h"
#include "Enemy.h"
#include "EnemyBuilding.h"

class Field {
public:
    Field(int width, int height);

    Field(const Field& other);
    Field& operator=(const Field& other);
    Field(Field&& other) noexcept;
    Field& operator=(Field&& other) noexcept;
    ~Field() = default;

    void setPlayer(std::unique_ptr<Player> player);
    void addEnemy(std::unique_ptr<Enemy> enemy);
    void addBuilding(std::unique_ptr<EnemyBuilding> building);
    void populateField(int impassable_count, int slowing_count);

    bool movePlayer(int dx, int dy);
    void moveEnemies();
    void updateBuildings();

    void display() const;
    bool isGameOver() const;
    Player* getPlayer();
    
private:
    bool isValid(int x, int y) const;
    void deepCopy(const Field& other);

    int width_;
    int height_;
    std::vector<std::vector<Cell>> grid_;
    std::unique_ptr<Player> player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
    std::vector<std::unique_ptr<EnemyBuilding>> buildings_;
};

#endif