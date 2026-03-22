#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <cmath>
#include <termios.h>
#include <signal.h>
#include <sys/select.h>

#include "playing_field.h"
#include "input.h"
#include "game.h"
#include "render.h"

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


volatile sig_atomic_t g_resized = 0;
volatile sig_atomic_t g_stop = 0;

void handle_resize(int) {
    g_resized = 1;
}

void handle_sigint(int) {
    g_stop = 1;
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



int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    Game game{};

    enable_raw_mode();
    std::cout << "\033[?1049h";  // Off scroll
    std::cout << "\033[?25l";    // Hide cursor
    std::cout << "\033[?1000h";  // basic mouse
    std::cout << "\033[?1006h";  // SGR mode (лучше)

    signal(SIGWINCH, handle_resize);
    signal(SIGINT, handle_sigint);


    Render::draw(game.getField());

    while (game.isRunning() && !g_stop) {
        if (g_resized) {
            g_resized = 0;
            Render::draw(game.getField());
        }

        if (key_available()) {
            const auto key = Input::readKey();
            game.handleInput(key);
            Render::draw(game.getField());
        }
    }

    disable_raw_mode();
    std::cout << "\033[?1049l"; // вернуть экран
    std::cout << "\033[?25h";   // показать курсор
    std::cout << "\033[?1000l";
    std::cout << "\033[?1006l";

    return 0;
}