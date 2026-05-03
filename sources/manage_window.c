/*
** ELPEPITAUX, PROJECT, 2026
** Tetris
** File description:
** manage_window
*/

#include "tetris.h"

WINDOW *create_window(int height, int width, int starty, int startx)
{
    WINDOW *window = NULL;

    window = newwin(height, width, starty, startx   );
    if (!window) {
        ERROR("Failed to create window");
    }

    return window;
}

void destroy_window(WINDOW *window)
{
    if (window)
        delwin(window);
}
