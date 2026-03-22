//
// Created by senyachka on 22.03.2026.
//

#include "render.h"
#include <cmath>
#include <iostream>
#include <unistd.h>
#include <sys/ioctl.h>


enum class Color {
    black,
    red,
    green,
    yellow,
    blue,
    magenta,
    cyan,
    white,
    standard_color
};

void change_background_color(const Color color) {
    switch (color) {
        case Color::black:
            std::cout << "\033[40m";
            break;
        case Color::red:
            std::cout << "\033[41m";
            break;
        case Color::green:
            std::cout << "\033[42m";
            break;
        case Color::yellow:
            std::cout << "\033[43m";
            break;
        case Color::blue:
            std::cout << "\033[44m";
            break;
        case Color::magenta:
            std::cout << "\033[45m";
            break;
        case Color::cyan:
            std::cout << "\033[46m";
            break;
        case Color::white:
            std::cout << "\033[47m";
            break;
        default:
            std::cout << "\033[0m";
    }
}

Color number_to_color(const int number) {
    switch (number) {
        case 1:
            return Color::red;
        case 2:
            return Color::green;
        case 3:
            return Color::yellow;
        case 4:
            return Color::blue;
        case 5:
            return Color::magenta;
        case 6:
            return Color::cyan;
        case 7:
            return Color::white;
        case 8:
            return Color::red;
        case 9:
            return Color::green;
        case 10:
            return Color::yellow;
        case 11:
            return Color::blue;
        default:
            return Color::standard_color;
    }
}

winsize get_window_size() {
    winsize w{};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w;
}

int calculate_value_width(int value) {
    int width = 0;
    while (value != 0) {
        width++;
        value /= 10;
    }
    return width;
}

void Render::drawString(
    const PlayingField& field,
    const int field_row,
    const int term_row,
    const int cell_height,
    const int cell_width
) {
    const int value_row = (cell_height - 2) / 2 + 1;

    for (int field_col = 0; field_col < field.get_size(); field_col++) {
        const int cell_degree = field.get_cell(field_col, field_row);
        const int cell_value = static_cast<int>(std::pow(2, cell_degree));
        const int value_width = calculate_value_width(cell_value);
        const int value_col = (cell_width - 2 - value_width) / 2 + 1;

        change_background_color(number_to_color(cell_degree));
        std::cout << "\033[30m";

        if (term_row == 0) {
            std::cout << "┏";
            for (int term_col = 1; term_col < cell_width-1; term_col++) std::cout << "━";
            std::cout << "┓";
        } else if (term_row == cell_height-1) {
            std::cout << "┗";
            for (int term_col = 1; term_col < cell_width-1; term_col++) std::cout << "━";
            std::cout << "┛";
        } else if (term_row == value_row && cell_value != 1) {
            std::cout << "┃";

            for (int term_col = 1; term_col < value_col; term_col++) std::cout << " ";
            std::cout << cell_value;
            for (int term_col = value_col+value_width; term_col < cell_width-1; term_col++) std::cout << " ";

            std::cout << "┃";
        } else {
            std::cout << "┃";
            for (int term_col = 1; term_col < cell_width-1; term_col++) std::cout << " ";
            std::cout << "┃";
        }

        change_background_color(Color::standard_color);
    }
}

void Render::draw(const PlayingField& field) {
    std::cout << "\0033[2J";  // Clear Terminal
    std::cout << "\033[H";  // Move cursor to start pos

    const auto w = get_window_size();
    const int margin_top = w.ws_row % field.get_size() / 2;
    const int margin_left = w.ws_col % field.get_size() / 2;
    const int margin_bottom = w.ws_row % field.get_size() - margin_top;
    const int margin_right = w.ws_col % field.get_size() - margin_left;
    const int cell_height = w.ws_row / field.get_size();
    const int cell_width = w.ws_col / field.get_size();

    for (int y = 0; y < margin_top; y++) for (int x = 0; x < w.ws_col; x++) std::cout << " ";

    for (int field_row = 0; field_row < field.get_size(); field_row++) {
        for (int term_row = 0; term_row < cell_height; term_row++) {
            for (int term_col = 0; term_col < margin_left; term_col++) std::cout << " ";
            drawString(field, field_row, term_row, cell_height, cell_width);
            for (int term_col = 0; term_col < margin_right; term_col++) std::cout << " ";
        }
    }

    for (int y = 0; y < margin_bottom; y++) for (int x = 0; x < w.ws_col; x++) std::cout << " ";

    std::cout.flush();
}
