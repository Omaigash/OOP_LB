#include "Field.h"
#include <random>
#include <algorithm>
#include <iostream>
#include <cmath>

Field::Field(int width, int height) : width_(width), height_(height) {
    if (width < 10 || width > 25 || height < 10 || height > 25) {
        throw std::invalid_argument("Field dimensions are out of bounds (10-25).");
    }
    grid_.resize(height, std::vector<Cell>(width));
}

Field::Field(const Field& other) {
    deepCopy(other);
}

Field& Field::operator=(const Field& other) {
    if (this != &other) {
        deepCopy(other);
    }
    return *this;
}

Field::Field(Field&& other) noexcept
    : width_(other.width_),
      height_(other.height_),
      grid_(std::move(other.grid_)),
      player_(std::move(other.player_)),
      enemies_(std::move(other.enemies_)),
      buildings_(std::move(other.buildings_)) {
    other.width_ = 0;
    other.height_ = 0;
}

Field& Field::operator=(Field&& other) noexcept {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        grid_ = std::move(other.grid_);
        player_ = std::move(other.player_);
        enemies_ = std::move(other.enemies_);
        buildings_ = std::move(other.buildings_);

        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

void Field::deepCopy(const Field& other) {
    width_ = other.width_;
    height_ = other.height_;
    grid_ = other.grid_;
    enemies_.clear();
    buildings_.clear();

    player_ = std::make_unique<Player>(*other.player_);

    for (const auto& enemy : other.enemies_) {
        enemies_.push_back(std::make_unique<Enemy>(*enemy));
    }
    for (const auto& building : other.buildings_) {
        buildings_.push_back(std::make_unique<EnemyBuilding>(*building));
    }
}

void Field::setPlayer(std::unique_ptr<Player> player) {
    player_ = std::move(player);
}
Player* Field::getPlayer() {
    return player_.get();
}

void Field::addEnemy(std::unique_ptr<Enemy> enemy) {
    enemies_.push_back(std::move(enemy));
}

void Field::addBuilding(std::unique_ptr<EnemyBuilding> building) {
    buildings_.push_back(std::move(building));
}

void Field::populateField(int impassable_count, int slowing_count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis_w(0, width_ - 1);
    std::uniform_int_distribution<> dis_h(0, height_ - 1);

    auto place_cells = [&](int count, CellType type) {
        for (int i = 0; i < count; ++i) {
            int x, y;
            do {
                x = dis_w(gen);
                y = dis_h(gen);
            } while ( (player_ && player_->getPosition().x == x && player_->getPosition().y == y) || grid_[y][x].getType() != CellType::kEmpty);
            grid_[y][x].setType(type);
        }
    };
    
    place_cells(impassable_count, CellType::kImpassable);
    place_cells(slowing_count, CellType::kSlowing);
}


bool Field::movePlayer(int dx, int dy) {
    if (!player_ || !player_->isAlive()) return false;
    
    if (player_->isSlowed()) {
        player_->setSlowed(false);
        std::cout << "You are slowed and cannot move this turn." << std::endl;
        return false;
    }

    Point current_pos = player_->getPosition();
    int new_x = current_pos.x + dx;
    int new_y = current_pos.y + dy;

    if (!isValid(new_x, new_y) || grid_[new_y][new_x].getType() == CellType::kImpassable) {
        return false;
    }

    for (const auto& enemy : enemies_) {
        if (enemy->isAlive() && enemy->getPosition().x == new_x && enemy->getPosition().y == new_y) {
             enemy->takeDamage(player_->getDamage());
             std::cout << "You attack an enemy for " << player_->getDamage() << " damage!" << std::endl;
             if (!enemy->isAlive()) {
                 std::cout << "You defeated an enemy!" << std::endl;
             }
            return true;
        }
    }
    
    player_->setPosition(new_x, new_y);

    if (grid_[new_y][new_x].getType() == CellType::kSlowing) {
        player_->setSlowed(true);
        std::cout << "You stepped on a slowing trap! You will be unable to move next turn." << std::endl;
    }

    return true;
}


void Field::moveEnemies() {
    if (!player_) return;
    Point player_pos = player_->getPosition();

    for (auto& enemy : enemies_) {
        if (!enemy->isAlive()) continue;

        Point enemy_pos = enemy->getPosition();
        int move_x = 0;
        int move_y = 0;
        int dx = player_pos.x - enemy_pos.x;
        int dy = player_pos.y - enemy_pos.y;

        if (std::abs(dx) > std::abs(dy)) {
            move_x = (dx > 0) ? 1 : -1;
        } 
        else if (dy != 0) { 
            move_y = (dy > 0) ? 1 : -1;
        }
        else if (dx != 0) {
            move_x = (dx > 0) ? 1 : -1;
        }

        int new_x = enemy_pos.x + move_x;
        int new_y = enemy_pos.y + move_y;

        Point new_pos = {new_x, new_y};

        if (new_pos == player_pos) {
            player_->takeDamage(enemy->getDamage());
            std::cout << "An enemy attacks you for " << enemy->getDamage() << " damage!" << std::endl;
        } else if (isValid(new_x, new_y) && grid_[new_y][new_x].getType() != CellType::kImpassable) {
            bool occupied_by_enemy = false;
            for(const auto& other_enemy : enemies_) {
                if(other_enemy->isAlive() && other_enemy->getPosition() == new_pos) {
                    occupied_by_enemy = true;
                    break;
                }
            }
            if (!occupied_by_enemy) {
                 enemy->setPosition(new_x, new_y);
            }
        }
    }
    enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), [](const auto& enemy) {
        return !enemy->isAlive();
    }), enemies_.end());
}


void Field::updateBuildings() {
    for (auto& building : buildings_) {
        building->tick();
        if (building->shouldSpawn()) {
            Point spawn_pos = building->getPosition();
            bool spawned = false;
            for (int dx = -1; dx <= 1 && !spawned; ++dx) {
                for (int dy = -1; dy <= 1 && !spawned; ++dy) {
                    if (dx == 0 && dy == 0) continue;
                    int new_x = spawn_pos.x + dx;
                    int new_y = spawn_pos.y + dy;
                    if (isValid(new_x, new_y) && grid_[new_y][new_x].getType() == CellType::kEmpty) {
                        bool occupied = false;
                        if(player_ && player_->getPosition() == Point{new_x, new_y}) occupied = true;
                        for(const auto& enemy : enemies_) {
                            if(enemy->getPosition() == Point{new_x, new_y}) occupied = true;
                        }
                        if (!occupied) {
                             std::cout << "A new enemy has spawned near a building!" << std::endl;
                            addEnemy(std::make_unique<Enemy>(new_x, new_y, 50, 5));
                            spawned = true;
                        }
                    }
                }
            }
        }
    }
}


void Field::display() const {
    std::vector<std::string> display_grid(height_, std::string(width_, '.'));

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            switch (grid_[y][x].getType()) {
                case CellType::kImpassable: display_grid[y][x] = '#'; break;
                case CellType::kSlowing:    display_grid[y][x] = 'S'; break;
                default:                    display_grid[y][x] = '.'; break;
            }
        }
    }
    
    for (const auto& building : buildings_) {
        Point pos = building->getPosition();
        if (isValid(pos.x, pos.y)) display_grid[pos.y][pos.x] = 'B';
    }

    for (const auto& enemy : enemies_) {
        if (enemy->isAlive()) {
            Point pos = enemy->getPosition();
            if (isValid(pos.x, pos.y)) display_grid[pos.y][pos.x] = 'E';
        }
    }

    if (player_ && player_->isAlive()) {
        Point pos = player_->getPosition();
        if (isValid(pos.x, pos.y)) display_grid[pos.y][pos.x] = 'P';
    }

    for (int y = 0; y < height_; ++y) {
        std::cout << display_grid[y] << std::endl;
    }

    if (player_) {
         std::cout << "Player HP: " << player_->getHealth() 
                   << " | Stance: " << (player_->getStance() == CombatStance::kMelee ? "Melee" : "Ranged")
                   << " (Damage: " << player_->getDamage() << ")" << std::endl;
    }
}


bool Field::isGameOver() const {
    return player_ && !player_->isAlive();
}

bool Field::isValid(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}