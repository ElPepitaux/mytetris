# mytetris

## Description

mytetris is a simple Tetris game written in C and displayed in the terminal with ncurses.
It supports classic pieces, automatic falling, rotation, movement, score tracking, pause, and hold.

## Dependencies

Install ncurses and its development headers.

### Debian / Ubuntu

```bash
sudo apt update
sudo apt install libncurses-dev
```

## Build

From the project root:

```bash
make
```

## Run

After building, launch the game with:

```bash
./tetris
```

## Controls

- Left arrow: move left
- Right arrow: move right
- Down arrow: speed up falling
- Up arrow or x: rotate piece
- c: hold / swap piece
- p: pause
- q: quit

## Next tasks

- [ ] Add a start screen and a game over screen
- [ ] Improve collision handling near walls during rotation
- [ ] Add levels and progressive speed increase
- [ ] Display the next piece
- [ ] Add proper game over detection
- [ ] Improve the HUD and overall interface
- [ ] Fix remaining gameplay and scoring inconsistencies

## Project layout

- headers/: header files
- sources/: source files
- Makefile: build configuration

