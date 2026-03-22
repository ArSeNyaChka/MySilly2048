//
// Created by senyachka on 22.03.2026.
//

#ifndef FOURTEENEIGHTYEIGHT_INPUT_H
#define FOURTEENEIGHTYEIGHT_INPUT_H


class Input {
    public:
    enum Key {
        KEY_UP,
        KEY_DOWN,
        KEY_LEFT,
        KEY_RIGHT,
        KEY_Q,
        KEY_UNKNOWN
    };

    static Key readKey();
};


#endif //FOURTEENEIGHTYEIGHT_INPUT_H