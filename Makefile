##
## ELPEPITAUX, PROJECT, 2026
## Tetris
## File description:
## Makefile
##

NAME	= tetris

CC = gcc

SRC = $(wildcard sources/*.c)

OBJ = $(SRC:.c=.o)

CFLAGS = -Wall -Wextra -Werror -lncurses
CFLAGS += -I./headers

all: $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(CFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: CFLAGS += -g -ggdb
debug: re