#include <iostream>
#include <cstdlib>
#include <ctime>
#include <sys/ioctl.h>
#include <unistd.h>
#include <cmath>
#include <termios.h>
#include <signal.h>
#include <sys/select.h>

#include "playing_field.h"

termios orig;


void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &orig);

    termios raw = orig;
    raw.c_lflag &= ~(ECHO | ICANON); // без эха и без Enter
    raw.c_cc[VMIN] = 1;              // минимум 1 символ
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig);
}

winsize get_window_size() {
    winsize w{};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w;
}

volatile sig_atomic_t resized = 0;
volatile sig_atomic_t stop = 0;

void handle_resize(int) {
    resized = 1;
}

void handle_sigint(int) {
    stop = 1;
}

enum Key {
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_Q,
    KEY_UNKNOWN
};

Key read_key() {
    char c;
    read(STDIN_FILENO, &c, 1);

    if (c == '\x1b') { // escape sequence
        char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) == 0) return KEY_UNKNOWN;
        if (read(STDIN_FILENO, &seq[1], 1) == 0) return KEY_UNKNOWN;

        if (seq[0] == '[') {
            switch (seq[1]) {
                case 'A': return KEY_UP;
                case 'B': return KEY_DOWN;
                case 'C': return KEY_RIGHT;
                case 'D': return KEY_LEFT;
            }
        }
        return KEY_UNKNOWN;
    }

    switch (c) {
        case 'q':
        case 4:  // EoF (^D)
            return KEY_Q;
        case 'a':
        case 'h':
            return KEY_LEFT;
        case 's':
        case 'j':
            return KEY_DOWN;
        case 'w':
        case 'k':
            return KEY_UP;
        case 'd':
        case 'l':
            return KEY_RIGHT;
        default:
            return KEY_UNKNOWN;
    }
}

bool key_available() {
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    timeval timeout = {0, 100000}; // 0.1 сек

    return select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout) > 0;
}

void print_field(const PlayingField& field) {
    for (int x = 0; x < field.get_size(); x++) {
        for (int y = 0; y < field.get_size(); y++) {
            std::cout << field.get_cell(y, x) << " ";  // Поле почемуто отзеркалилось
        }
        std::cout << std::endl;
    }
}

// void draw_cell_string(const PlayingField& field) {}

int calculate_value_width(int value) {
    int width = 0;
    while (value != 0) {
        width++;
        value /= 10;
    }
    return width;
}

void draw_field_string(
    const PlayingField& field,
    const int field_row,
    const int term_row,
    const int cell_height,
    const int cell_width
) {
    const int value_row = (cell_height - 2) / 2 + 1;

    for (int field_col = 0; field_col < field.get_size(); field_col++) {
        const int cell_value = static_cast<int>(std::pow(2, field.get_cell(field_col, field_row)));
        const int value_width = calculate_value_width(cell_value);
        const int value_col = (cell_width - 2 - value_width) / 2 + 1;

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
    }
}

void draw_frame(const PlayingField& field) {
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
            draw_field_string(field, field_row, term_row, cell_height, cell_width);
            for (int term_col = 0; term_col < margin_right; term_col++) std::cout << " ";
        }
    }

    for (int y = 0; y < margin_bottom; y++) for (int x = 0; x < w.ws_col; x++) std::cout << " ";

    std::cout.flush();
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    PlayingField playing_field(4);

    enable_raw_mode();
    std::cout << "\033[?1049h";  // Off scroll
    std::cout << "\033[?25l";    // Hide cursor
    std::cout << "\033[?1000h";  // basic mouse
    std::cout << "\033[?1006h";  // SGR mode (лучше)

    signal(SIGWINCH, handle_resize);
    signal(SIGINT, handle_sigint);

    bool running = true;


    draw_frame(playing_field);

    while (running) {
        if (resized) {
            resized = 0;
            draw_frame(playing_field);
        }

        if (stop) {
            running = false;
        }

        if (key_available()) {
            const Key key = read_key();

            bool result = false;

            switch (key) {
                case KEY_LEFT:
                    result = playing_field.move(Direction::Left);
                    break;
                case KEY_DOWN:
                    result = playing_field.move(Direction::Down);
                    break;
                case KEY_UP:
                    result = playing_field.move(Direction::Up);
                    break;
                case KEY_RIGHT:
                    result = playing_field.move(Direction::Right);
                    break;
                case KEY_Q:
                    running = false;
                    break;
                default:
                    continue;
            }

            draw_frame(playing_field);
        }
    }

    disable_raw_mode();
    std::cout << "\033[?1049l"; // вернуть экран
    std::cout << "\033[?25h";   // показать курсор
    std::cout << "\033[?1000l";
    std::cout << "\033[?1006l";

    return 0;
}