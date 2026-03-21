#include <iostream>
#include <optional>
#include <cstdlib>
#include <ctime>
#include "playing_field.h"


void print_field(const PlayingField& field) {
    for (int x = 0; x < field.get_size(); x++) {
        for (int y = 0; y < field.get_size(); y++) {
            std::cout << field.get_cell(y, x) << " ";  // Поле почемуто отзеркалилось
        }
        std::cout << std::endl;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    PlayingField playing_field(4);

    std::cout << "move like vim (\"hjkl\") and 'q' to out.\nEnjoy!" << std::endl;

    while (true) {
        print_field(playing_field);
        std::cout << std::endl << ": ";

        char command;
        std::cin >> command;

        bool result = false;

        switch (command) {
            case 'h':
                result = playing_field.move(Direction::Left);
                break;
            case 'j':
                result = playing_field.move(Direction::Down);
                break;
            case 'k':
                result = playing_field.move(Direction::Up);
                break;
            case 'l':
                result = playing_field.move(Direction::Right);
                break;
            case 'q':
                return 0;
            default:
                continue;
        }

        // std::cout << result << std::endl;
    }
}