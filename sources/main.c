/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** main
*/

#include "tetris.h"

int main(void)
{
    tetris_t tetris = init_tetris();
    shape_t currentShape = create_random_shape(MAP_WIDTH / 2 - 1, 0);

    while (tetris._state != EXIT) {
        delta_time(&tetris);
        get_input(&tetris, &currentShape);

        display_ath(tetris);
        display_map(tetris, currentShape);

        wrefresh(tetris._windowGame);
        wrefresh(tetris._windowAth);

        usleep(16000);

        currentShape = down_shape(currentShape, tetris._deltaTime, &tetris);
    }
    destroy_tetris(tetris);
    return 0;
}