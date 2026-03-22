//
// Created by senyachka on 22.03.2026.
//

#include "game.h"

Game::Game(const int size) : m_field(size), m_running(true) {}

bool Game::isRunning() const {
    return m_running;
}

void Game::handleInput(const Input::Key key) {
    switch (key) {
        case Input::KEY_LEFT:
            m_field.move(Direction::Left);
            break;
        case Input::KEY_DOWN:
            m_field.move(Direction::Down);
            break;
        case Input::KEY_UP:
            m_field.move(Direction::Up);
            break;
        case Input::KEY_RIGHT:
            m_field.move(Direction::Right);
            break;
        case Input::KEY_Q:
            m_running = false;
            break;
        default:;
    }
}

const PlayingField &Game::getField() const {
    return m_field;
}
