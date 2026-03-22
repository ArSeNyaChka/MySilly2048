//
// Created by senyachka on 22.03.2026.
//

#include "input.h"
#include <signal.h>

Input::Key Input::readKey() {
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