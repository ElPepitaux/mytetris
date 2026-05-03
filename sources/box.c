/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** box
*/

#include "tetris.h"

box_t create_box(int x, int y, enum COLOR color)
{
    box_t box = {0};

    box._x = x;
    box._y = y;
    box._height = BOX_HEIGHT;
    box._width = BOX_WIDTH;
    box._color = color;
    return box;
}

box_t down_box(box_t box, float deltaTime)
{
    static float current_time = 0.0f;

    current_time += deltaTime;
    if (current_time >= DOWN_DELAY_S) {
        box._y += 1;
        current_time = 0.0f;
    }

    if (box._y + box._height > 20) {
        box._y = 0;
    }

    return box;
}

int check_collision(box_t box, tetris_t *tetris)
{
    if (box._y + box._height > tetris->_map._height) {
        return 1;
    }
    if (box._x < 0 || box._x + box._width > tetris->_map._width) {
        return 1;
    }
    return 0;
}

void move_box(box_t *box, enum MOVE move, tetris_t *tetris)
{
    int old_x = box->_x;
    int old_y = box->_y;
    switch (move) {
        case LEFT:
            box->_x -= 1;
            break;
        case RIGHT:
            box->_x += 1;
            break;
        case DOWN:
            box->_y += 1;
            break;
    }
    if (check_collision(*box, tetris)) {
        box->_x = old_x;
        box->_y = old_y;
    }
}