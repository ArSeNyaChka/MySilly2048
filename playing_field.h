//
// Created by senyachka on 21.03.2026.
//

#ifndef FOURTEENEIGHTYEIGHT_PLAYING_FIELD_H
#define FOURTEENEIGHTYEIGHT_PLAYING_FIELD_H

#include <optional>


enum class Direction {
    Up, Down, Left, Right
};

class PlayingField {
public:
    struct Cell {
        int x;
        int y;
        int &value;
    };

private:
    int m_size;
    int **m_field;

    [[nodiscard]] std::optional<Cell> get_nearby_cell(int x, int y, Direction) const;
    bool move_cell(int x, int y, Direction);
    bool move_field(Direction);
    void spawn_cell();

public:
    PlayingField(int size);
    ~PlayingField();
    PlayingField(const PlayingField &);
    PlayingField &operator=(const PlayingField &);

    bool move(Direction);
    [[nodiscard]] int get_size() const;
    [[nodiscard]] int get_cell(int x, int y) const;
};


#endif //FOURTEENEIGHTYEIGHT_PLAYING_FIELD_H