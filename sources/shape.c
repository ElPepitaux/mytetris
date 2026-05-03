/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** shape
*/

#include "tetris.h"

void create_shape_boxes_I(box_t *boxes, int x, int y, enum COLOR color)
{
    for (int i = 0; i < 4; i++) {
        boxes[i] = create_box(x + i, y, color);
    }
}

void create_shape_boxes_O(box_t *boxes, int x, int y, enum COLOR color)
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            boxes[i * 2 + j] = create_box(x + j, y + i, color);
        }
    }
}

void create_shape_boxes_T(box_t *boxes, int x, int y, enum COLOR color)
{
    for (int i = 0; i < 3; i++) {
        boxes[i] = create_box(x + i, y, color);
    }
    boxes[3] = create_box(x + 1, y + 1, color);
}

void create_shape_boxes_S(box_t *boxes, int x, int y, enum COLOR color)
{
    boxes[0] = create_box(x + 1, y, color);
    boxes[1] = create_box(x + 2, y, color);
    boxes[2] = create_box(x, y + 1, color);
    boxes[3] = create_box(x + 1, y + 1, color);
}

void create_shape_boxes_Z(box_t *boxes, int x, int y, enum COLOR color)
{
    boxes[0] = create_box(x, y, color);
    boxes[1] = create_box(x + 1, y, color);
    boxes[2] = create_box(x + 1, y + 1, color);
    boxes[3] = create_box(x + 2, y + 1, color);
}

void create_shape_boxes_J(box_t *boxes, int x, int y, enum COLOR color)
{
    for (int i = 0; i < 3; i++) {
        boxes[i] = create_box(x + i, y, color);
    }
    boxes[3] = create_box(x + 2, y + 1, color);
}

void create_shape_boxes_L(box_t *boxes, int x, int y, enum COLOR color)
{
    for (int i = 0; i < 3; i++) {
        boxes[i] = create_box(x + i, y, color);
    }
    boxes[3] = create_box(x, y + 1, color);
}

shape_t create_shape(int x, int y, enum SHAPE_TYPE type)
{
    shape_t shape = {0};

    shape._type = type;
    switch (shape._type) {
        case SHAPE_I:
            create_shape_boxes_I(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_O:
            create_shape_boxes_O(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_T:
            create_shape_boxes_T(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_S:
            create_shape_boxes_S(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_Z:
            create_shape_boxes_Z(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_J:
            create_shape_boxes_J(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_L:
            create_shape_boxes_L(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        default:
            ERROR("Invalid shape type");
            break;
    }
    return shape;
}

shape_t create_random_shape(int x, int y)
{
    shape_t shape = {0};

    shape._type = (enum SHAPE_TYPE)(rand() % 7) + 1;
    switch (shape._type) {
        case SHAPE_I:
            create_shape_boxes_I(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_O:
            create_shape_boxes_O(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_T:
            create_shape_boxes_T(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_S:
            create_shape_boxes_S(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_Z:
            create_shape_boxes_Z(shape._boxes, x, y, (enum COLOR)  shape._type);
            break;
        case SHAPE_J:
            create_shape_boxes_J(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        case SHAPE_L:
            create_shape_boxes_L(shape._boxes, x, y, (enum COLOR) shape._type);
            break;
        default:
            ERROR("Invalid shape type");
            break;
    }
    return shape;
}

void draw_shape(WINDOW *window, shape_t shape)
{
    for (int i = 0; i < 4; i++) {
        box_t box = shape._boxes[i];

        wattron(window, COLOR_PAIR(box._color));
        mvwaddch(window, box._y + MAP_START_Y, box._x + MAP_START_X, ' ' | A_REVERSE);
        wattroff(window, COLOR_PAIR(box._color));
    }
}

int can_move_shape(shape_t *shape, enum MOVE move, tetris_t *tetris)
{
    for (int i = 0; i < 4; i++) {
        int new_x = shape->_boxes[i]._x;
        int new_y = shape->_boxes[i]._y;

        if (move == LEFT) new_x--;
        if (move == RIGHT) new_x++;
        if (move == DOWN) new_y++;

        if (new_x < 0 || new_x >= tetris->_map._width)
            return 0;

        if (new_y < 0 || new_y >= tetris->_map._height)
            return 0;
        if (tetris->_map._grid[new_y][new_x] != EMPTY)
            return 0;
    }
    return 1;
}

void move_shape(shape_t *shape, enum MOVE move, tetris_t *tetris)
{
    if (!can_move_shape(shape, move, tetris))
        return;

    for (int i = 0; i < 4; i++) {
        if (move == LEFT) shape->_boxes[i]._x--;
        if (move == RIGHT) shape->_boxes[i]._x++;
        if (move == DOWN) shape->_boxes[i]._y++;
    }
}

void lock_shape(shape_t *shape, tetris_t *tetris)
{
    for (int i = 0; i < 4; i++) {
        int x = shape->_boxes[i]._x;
        int y = shape->_boxes[i]._y;

        if (y >= 0 && y < MAP_HEIGHT &&
            x >= 0 && x < MAP_WIDTH) {
            tetris->_map._grid[y][x] = BOX_CHAR;
        }
    }
}

shape_t down_shape(shape_t shape, float deltaTime, tetris_t *tetris)
{
    static float timer = 0;

    timer += deltaTime;
    if (timer >= DOWN_DELAY_S) {
        timer = 0;
        if (can_move_shape(&shape, DOWN, tetris)) {
            move_shape(&shape, DOWN, tetris);
        } else {
            lock_shape(&shape, tetris);
            check_full_lines(tetris);
            tetris->_isHoldUsed = 0;
            shape = create_random_shape(MAP_WIDTH / 2 - 1, 0);
        }
    }
    return shape;
}

void rotate_shape_clockwise(shape_t *shape, tetris_t *tetris)
{
    box_t original_boxes[4];
    for (int i = 0; i < 4; i++) {
        original_boxes[i] = shape->_boxes[i];
    }

    int center_x = shape->_boxes[1]._x;
    int center_y = shape->_boxes[1]._y;

    for (int i = 0; i < 4; i++) {
        int x = shape->_boxes[i]._x - center_x;
        int y = shape->_boxes[i]._y - center_y;

        int new_x = -y + center_x;
        int new_y = x + center_y;

        shape->_boxes[i]._x = new_x;
        shape->_boxes[i]._y = new_y;
    }

    if (!can_move_shape(shape, DOWN, tetris)) {
        for (int i = 0; i < 4; i++) {
            shape->_boxes[i] = original_boxes[i];
        }
    }
}