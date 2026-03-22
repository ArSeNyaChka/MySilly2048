//
// Created by senyachka on 21.03.2026.
//

#include "playing_field.h"

#include <optional>
#include <cstdlib>


PlayingField::PlayingField(const int size) : m_size(size) {
    m_field = new int*[size];
    for (int i = 0; i < size; i++) {
        m_field[i] = new int[size];
        for (int j = 0; j < size; j++)
            m_field[i][j] = 0;
    }

    m_field[rand() % m_size][rand() % m_size] = 1;
}

PlayingField::~PlayingField() {
    for (int i = 0; i < m_size; i++)
        delete[] m_field[i];
    delete[] m_field;
}

PlayingField::PlayingField(const PlayingField &pf) : m_size(pf.m_size) {
    m_field = new int*[m_size];
    for (int i = 0; i < m_size; i++) {
        m_field[i] = new int[m_size];
        for (int j = 0; j < m_size; j++)
            m_field[i][j] = pf.m_field[i][j];
    }
}

PlayingField &PlayingField::operator=(const PlayingField &pf) {
    if (this == &pf)
        return *this;

    int **new_field = new int*[m_size];
    for (int i = 0; i < m_size; i++) {
        new_field[i] = new int[m_size];
        for (int j = 0; j < m_size; j++)
            new_field[i][j] = pf.m_field[i][j];
    }

    for (int i = 0; i < m_size; i++)
        delete[] m_field[i];
    delete[] m_field;

    m_field = new_field;
    m_size = pf.m_size;

    return *this;
}

std::optional<PlayingField::Cell> PlayingField::get_nearby_cell(int x, int y, const Direction direction) const {
    switch (direction) {
        case Direction::Up: y--; break;
        case Direction::Down: y++; break;
        case Direction::Left: x--; break;
        case Direction::Right: x++; break;
    }

    if (x < 0 || x >= m_size || y < 0 || y >= m_size)
        return std::nullopt;
    return PlayingField::Cell{x, y, m_field[x][y]};
}

bool PlayingField::move_cell(const int x, const int y, const Direction direction) {
    if (m_field[x][y] == 0) return false;

    const auto nearby_cell = get_nearby_cell(x, y, direction);

    if (nearby_cell == std::nullopt) return false;  // Wall

    if (nearby_cell->value == 0) {  // Void
        nearby_cell->value = m_field[x][y];
        m_field[x][y] = 0;
        move_cell(nearby_cell->x, nearby_cell->y, direction);
        return true;
    }

    if (nearby_cell->value != m_field[x][y]) return false;  // Another Cell

    nearby_cell->value++;
    m_field[x][y] = 0;
    move_cell(nearby_cell->x, nearby_cell->y, direction);
    return true;
}

bool PlayingField::move_field(const Direction direction) {
    int movement = 0;
    switch (direction) {
        case Direction::Up:
        case Direction::Left:
            for (int x = 0; x < m_size; x++)
                for (int y = 0; y < m_size; y++)
                    movement += move_cell(x, y, direction);
            break;

        case Direction::Down:
        case Direction::Right:
            for (int x = m_size-1; x >= 0; --x)
                for (int y = m_size-1; y >= 0; --y)
                    movement += move_cell(x, y, direction);
            break;
    }

    return movement;
}

void PlayingField::spawn_cell() {
    int x, y;

    do {
        x = rand() % m_size;
        y = rand() % m_size;
    } while (m_field[x][y] != 0);

    m_field[x][y] = 1;
}

bool PlayingField::move(Direction direction) {
    bool movement = move_field(direction);

    if (movement) spawn_cell();

    return movement;
}

int PlayingField::get_size() const {
    return m_size;
}

int PlayingField::get_cell(int x, int y) const {
    return m_field[x][y];
}
