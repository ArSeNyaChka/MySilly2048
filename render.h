//
// Created by senyachka on 22.03.2026.
//

#ifndef FOURTEENEIGHTYEIGHT_RENDER_H
#define FOURTEENEIGHTYEIGHT_RENDER_H
#include "playing_field.h"


class Render {
    static void drawString(
        const PlayingField& field,
        int field_row,
        int term_row,
        int cell_height,
        int cell_width
    );

public:
    static void draw(const PlayingField& field);
};


#endif //FOURTEENEIGHTYEIGHT_RENDER_H