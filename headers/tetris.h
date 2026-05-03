/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** tetris
*/

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

#include <ncurses.h>

#define ERROR(MSG) fprintf(stderr, "file: %s, line: %d, error: %s\n", __FILE__, __LINE__, MSG); exit(84)

#define UNUSED __attribute__((unused))

#define BOX_WIDTH 1
#define BOX_HEIGHT 1
#define BOX_CHAR '#'
#define DOWN_DELAY_S 1

#define EMPTY ' '

#define MAP_WIDTH 10
#define MAP_HEIGHT 20
#define MAP_START_X 1
#define MAP_START_Y 1

enum COLOR {
    RED = 1,
    GREEN = 2,
    YELLOW = 3,
    BLUE = 4,
    MAGENTA = 5,
    CYAN = 6,
    ORANGE = 7,
};

enum STATE {
    RUNNING,
    PAUSED,
    GAME_OVER,
    EXIT
};

enum MOVE {
    LEFT,
    RIGHT,
    DOWN
};

typedef struct  block_s {
    int _x;
    int _y;

    int _height;
    int _width;

    enum COLOR _color;
} box_t;

enum SHAPE_TYPE {
    UNDEFINED = -1,
    SHAPE_I = 6,
    SHAPE_O = 3,
    SHAPE_T = 5,
    SHAPE_S = 2,
    SHAPE_Z = 1,
    SHAPE_J = 4,
    SHAPE_L = 7,
    NB_SHAPES
};

typedef struct shape_s {
    enum SHAPE_TYPE _type;
    box_t _boxes[4];
} shape_t;

typedef struct map_s {
    int _width;
    int _height;

    char _grid[MAP_HEIGHT][MAP_WIDTH];

    int _nbrShapes;
    shape_t _shapes[100];
} map_t;

typedef struct tetris_s {
    int _score;
    enum STATE _state;

    WINDOW *_windowAth;
    WINDOW *_windowGame;

    map_t _map;

    float _deltaTime;
    enum SHAPE_TYPE _holdShapeType;
    int _isHoldUsed;
} tetris_t;

typedef struct action_s {
    int _ch;
    void (*_action)(tetris_t *tetris, shape_t *currentshape);
} action_t;

WINDOW *create_window(int height, int width, int starty, int startx);
void destroy_window(WINDOW *window);

tetris_t init_tetris(void);
void destroy_tetris(tetris_t tetris);
void display_ath(tetris_t tetris);
void display_map(tetris_t tetris, shape_t currentShape);
void delta_time(tetris_t *tetris);
void check_full_lines(tetris_t *tetris);

box_t create_box(int x, int y, enum COLOR color);
void move_box(box_t *box, enum MOVE move, tetris_t *tetris);

void get_input(tetris_t *tetris, shape_t *currentShape);

shape_t create_random_shape(int x, int y);
shape_t create_shape(int x, int y, enum SHAPE_TYPE type);
void draw_shape(WINDOW *window, shape_t shape);
void move_shape(shape_t *shape, enum MOVE move, tetris_t *tetris);
shape_t down_shape(shape_t shape, float deltaTime, tetris_t *tetris);
void rotate_shape_clockwise(shape_t *shape, tetris_t *tetris);