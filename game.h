//
// Created by senyachka on 22.03.2026.
//

#ifndef FOURTEENEIGHTYEIGHT_GAME_H
#define FOURTEENEIGHTYEIGHT_GAME_H
#include "playing_field.h"
#include "input.h"


class Game {
private:
    PlayingField m_field;
    bool m_running;

public:
    Game(int size = 4);
    bool isRunning() const;
    void handleInput(Input::Key);
    [[nodiscard]] const PlayingField &getField() const;
};


#endif //FOURTEENEIGHTYEIGHT_GAME_H