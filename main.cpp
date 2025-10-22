#include <iostream>
#include <memory>
#include "Field.h"

void printHelp() {
    std::cout << "Controls:\n"
              << "  w - up, a - left, s - down, d - right\n"
              << "  f - switch combat stance (melee/ranged)\n"
              << "  q - quit game\n"
              << "Legend: P - Player, E - Enemy, B - Building, # - Wall, S - Slow Trap\n"
              << "---------------------------------------------------------\n";
}

int main() {
    try {
        constexpr int kFieldWidth = 20;
        constexpr int kFieldHeight = 15;
        
        Field game_field(kFieldWidth, kFieldHeight);
        
        auto player = std::make_unique<Player>(1, 1, 100, 15, 10);
        game_field.setPlayer(std::move(player));
        
        game_field.addEnemy(std::make_unique<Enemy>(15, 10, 50, 5));
        game_field.addEnemy(std::make_unique<Enemy>(5, 8, 50, 5));
        
        game_field.addBuilding(std::make_unique<EnemyBuilding>(18, 13, 5));

        game_field.populateField(15, 10);
        
        printHelp();

        char input;
        bool turn_processed;

        while (true) {
            game_field.display();

            if (game_field.isGameOver()) {
                std::cout << "GAME OVER!" << std::endl;
                break;
            }

            std::cout << "Enter your move: ";
            std::cin >> input;
            turn_processed = false;

            switch (input) {
                case 'w': turn_processed = game_field.movePlayer(0, -1); break;
                case 'a': turn_processed = game_field.movePlayer(-1, 0); break;
                case 's': turn_processed = game_field.movePlayer(0, 1); break;
                case 'd': turn_processed = game_field.movePlayer(1, 0); break;
                case 'f':
                    if (game_field.getPlayer()) {
                        game_field.getPlayer()->switchStance();
                        std::cout << "Player switched combat stance." << std::endl;
                        turn_processed = true;
                    }
                    break;
                case 'q':
                    std::cout << "Quitting game." << std::endl;
                    return 0;
                default:
                    std::cout << "Invalid input. Try again." << std::endl;
                    continue; 
            }
            
            if (turn_processed) {
                game_field.moveEnemies();
                game_field.updateBuildings();
            } else {
                 std::cout << "You can't move there." << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}