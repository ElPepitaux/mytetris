/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** tetris
*/

#include "tetris.h"

void init_colors(void)
{
    init_pair(RED, COLOR_RED, COLOR_BLACK);
    init_pair(GREEN, COLOR_GREEN, COLOR_BLACK);
    init_pair(YELLOW, COLOR_YELLOW, COLOR_BLACK);
    init_pair(BLUE, COLOR_BLUE, COLOR_BLACK);
    init_pair(MAGENTA, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(CYAN, COLOR_CYAN, COLOR_BLACK);
    init_pair(ORANGE, COLOR_YELLOW, COLOR_RED);
}

void init_map(map_t *map, int width, int height)
{
    map->_width = width;
    map->_height = height;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            map->_grid[i][j] = ' ';
        }
    }
    map->_nbrShapes = 0;
    map->_shapes[0] = (shape_t){0};
}

tetris_t init_tetris(void)
{
    tetris_t tetris;

    initscr();
    noecho();
    curs_set(0);
    start_color();
    cbreak();
    init_colors();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    srand(time(NULL));

    tetris._score = 0;
    tetris._state = RUNNING;
    tetris._windowGame = create_window(22, 12, 5, 5);
    tetris._windowAth = create_window(3, 20, 0, 0);
    init_map(&tetris._map, MAP_WIDTH, MAP_HEIGHT);
    if (!tetris._windowGame || !tetris._windowAth) {
        endwin();
        ERROR("Failed to create window");
    }
    tetris._holdShapeType = UNDEFINED;
    tetris._isHoldUsed = 0;
    return tetris;
}

void destroy_tetris(tetris_t tetris)
{
    destroy_window(tetris._windowAth);
    destroy_window(tetris._windowGame);
    endwin();
}

void display_hold(tetris_t tetris)
{
    mvwprintw(tetris._windowAth, 0, 10, "Hold: ");
    if (tetris._holdShapeType != UNDEFINED) {
        shape_t holdShape = create_shape(14, 0, tetris._holdShapeType);
        mvwprintw(tetris._windowAth, 0, 15, " ");
        draw_shape(tetris._windowAth, holdShape);
    }
}

void display_ath(tetris_t tetris)
{
    mvwprintw(tetris._windowAth, 0, 0, "Score: %d", tetris._score);
    display_hold(tetris);
}


void display_map(tetris_t tetris, shape_t shape)
{
    for (int y = 0; y < tetris._map._height; y++) {
        for (int x = 0; x < tetris._map._width; x++) {

            if (tetris._map._grid[y][x] == EMPTY)
                mvwaddch(tetris._windowGame, y + MAP_START_Y, x + MAP_START_X, ' ');
            else
                mvwaddch(tetris._windowGame, y + MAP_START_Y, x + MAP_START_X, BOX_CHAR | A_REVERSE);
        }
    }

    draw_shape(tetris._windowGame, shape);

    for (int i = 0; i < tetris._map._nbrShapes; i++) {
        draw_shape(tetris._windowGame, tetris._map._shapes[i]);
    }

    box(tetris._windowGame, '|', '_');
}

void delta_time(tetris_t *tetris)
{
    static struct timespec last = {0};
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);

    if (last.tv_sec == 0 && last.tv_nsec == 0) {
        last = now;
        tetris->_deltaTime = 0.0f;
        return;
    }

    float delta =
        (now.tv_sec - last.tv_sec) +
        (now.tv_nsec - last.tv_nsec) / 1000000000.0f;

    last = now;
    tetris->_deltaTime = delta;
}

void check_full_lines(tetris_t *tetris)
{
    for (int y = 0; y < tetris->_map._height; y++) {
        int full = 1;
        for (int x = 0; x < tetris->_map._width; x++) {
            if (tetris->_map._grid[y][x] == EMPTY) {
                full = 0;
                break;
            }
        }
        if (full) {
            for (int j = y; j > 0; j--) {
                for (int i = 0; i < tetris->_map._width; i++) {
                    tetris->_map._grid[j][i] = tetris->_map._grid[j - 1][i];
                }
            }
            for (int i = 0; i < tetris->_map._width; i++) {
                tetris->_map._grid[0][i] = EMPTY;
            }
            tetris->_score += 100;
        }
    }
}