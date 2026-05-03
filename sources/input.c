/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** input
*/

#include "tetris.h"

void exit_game(tetris_t *tetris, shape_t *currentShape UNUSED)
{
    tetris->_state = EXIT;
}

void pause_game(tetris_t *tetris, shape_t *currentShape UNUSED)
{
    tetris->_state = (tetris->_state == PAUSED) ? RUNNING : PAUSED;
}

void key_right(tetris_t *tetris, shape_t *currentShape)
{
    if (tetris->_state != RUNNING)
        return;

    move_shape(currentShape, RIGHT, tetris);
}

void key_left(tetris_t *tetris, shape_t *currentShape)
{
    if (tetris->_state != RUNNING)
        return;

    move_shape(currentShape, LEFT, tetris);
}

void key_down(tetris_t *tetris, shape_t *currentShape)
{
    if (tetris->_state != RUNNING)
        return;

    move_shape(currentShape, DOWN, tetris);
}

void rotate_shape_clockwise_input(tetris_t *tetris, shape_t *currentShape)
{
    if (tetris->_state != RUNNING)
        return;

    rotate_shape_clockwise(currentShape, tetris);
}

void hold_shape_input(tetris_t *tetris, shape_t *currentShape)
{
    if (tetris->_state != RUNNING)
        return;
    if (tetris->_isHoldUsed)
        return;

    if (tetris->_holdShapeType == UNDEFINED) {
        tetris->_holdShapeType = currentShape->_type;
        *currentShape = create_random_shape(MAP_WIDTH / 2 - 1, 0);
    } else {
        shape_t temp = create_shape(MAP_WIDTH / 2 - 1, 0, tetris->_holdShapeType);
        tetris->_holdShapeType = currentShape->_type;
        *currentShape = temp;
    }
    tetris->_isHoldUsed = 1;
}

static const action_t actions[] = {
    {'p', pause_game},
    {'q', exit_game},
    {KEY_RIGHT, key_right},
    {KEY_LEFT, key_left},
    {KEY_DOWN, key_down},
    {KEY_UP, rotate_shape_clockwise_input},
    {'x', rotate_shape_clockwise_input},
    {'c', hold_shape_input},
    {0, NULL}
};

void get_input(tetris_t *tetris, shape_t *currentShape)
{
    int ch = getch();

    for (size_t i = 0; actions[i]._action != NULL; i++) {
        if (ch == actions[i]._ch) {
            actions[i]._action(tetris, currentShape);
            break;
        }
    }
}