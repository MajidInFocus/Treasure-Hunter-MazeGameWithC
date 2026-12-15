# Labyrinth: Treasure Hunter

A terminal game written in C89. Grab the treasure, get it to the goal, and don't get caught by the enemy patrolling the maze. Once you take the treasure, the enemy gets angry and faster.

![C89](https://img.shields.io/badge/C-C89-A8B9CC?logo=c&logoColor=white)
![Linux](https://img.shields.io/badge/runs%20in-Linux%20terminal-333333?logo=linux&logoColor=white)
![Curtin](https://img.shields.io/badge/Curtin%20University-COMP1000-1F3B5A)

<!-- Record a short GIF of a game (a few moves, an undo, a win or a loss), save it as docs/gameplay.gif, then delete these comment markers:
![Gameplay](docs/gameplay.gif)
-->

Built for COMP1000 Unix & C Programming at Curtin University.

## How it plays

| Key | Action |
|---|---|
| `w` `a` `s` `d` | Move one step. No Enter needed. |
| `u` | Undo the last move, all the way back to the start if you want |
| `q` | Quit |

- The maze is loaded from a text file and drawn in colour: white walls, green goal, yellow treasure, blue player, red enemy.
- The goal acts like a wall until you're carrying the treasure.
- The enemy moves twice for every move you make. After you take the treasure it goes furious: three moves per turn and a red background.
- Undo rewinds everything: your position, the enemy's position and direction, and the treasure if you'd picked it up.

## Under the hood

**A dynamic 2D map.** The map size comes from the first line of the file, and the grid is allocated with `malloc` at that size instead of being hard-coded, so any map that fits on screen works.

**An enemy that patrols instead of chasing.** An enemy that hunted you down at double speed would make the game unwinnable, so it follows corridor rules instead. On every step it checks forward, left and right relative to the way it's facing. In a corridor it keeps going. At an intersection it picks a path at random and turns 90°. At a dead end it turns 180° and heads back. The enemy character changes with its direction (`^ > v <`), and it treats the treasure and goal as walls.

**Undo built on a generic linked list.** The linked list stores `void *` data, and the undo module uses it as a stack. Before each move, a snapshot of the game state is pushed on. If the move turns out to be invalid, like walking into a wall, the snapshot is thrown away, so the history only holds real moves. Pressing `u` pops the latest snapshot and restores it. An empty stack means you're back at the start, so `u` does nothing.

**One struct, no globals.** The whole game state lives in a single `GameMap` struct passed around by pointer. Each module only touches what it needs.

**Instant key presses.** The terminal is switched out of canonical mode and echo is turned off with `termios`, so a key registers the moment you press it. Both are restored when the game ends.

**Strict C.** C89 only, with `/* */` comments, header guards on every header and a hand-written Makefile. The unit's coding standard bans global variables, `exit()`, `goto`, `continue`, `break` outside a `switch`, and more than one return per function, so the code avoids all of them.

## Architecture

Ten source files, each with one job. `main` hands control to the game loop in `game`, which drives the actors (`map`, `player`, `enemy`, `undo`). Those sit on top of the linked list and the utility modules.

<img src="docs/architecture.png" alt="File dependency diagram: main to game, game to map, player, enemy and undo, undo to linkedlist, and the utility modules terminal, color and random" width="600">

| File | Job |
|---|---|
| `main.c` | Checks the command-line arguments and starts the game |
| `game.c` | The game loop: redraw, check win/lose, read a key, then move, undo or quit |
| `map.c` | The `GameMap` struct, allocating and freeing the 2D grid, loading the map file, drawing in colour |
| `player.c` | Turns a key into a move and checks it against borders, walls and the goal |
| `enemy.c` | The patrol rules, two or three steps per turn |
| `undo.c` | The game-state snapshot struct, plus push and pop |
| `linkedlist.c` | Generic singly linked list used as a LIFO stack |
| `terminal.c`, `random.c`, `color.c` | Raw terminal input, random numbers and ANSI colours (provided with the assignment) |

The game loop:

<img src="docs/game_loop.png" alt="Game loop flowchart: validate arguments, run the game, redraw, check for a win or loss, read a key, push a snapshot and move, undo or quit" width="450">

## Run it

Needs `gcc`, `make` and a Linux terminal with ANSI colour support.

```bash
make                    # builds ./labyrinth
./labyrinth map.txt     # play
make clean              # removes object files and the executable
```

Running it with no map file, or more than one, prints an error and exits without starting the game.

The map file starts with the number of rows and columns, followed by the grid as numbers: `0` empty, `1` wall, `2` goal, `3` treasure, `4` player, `5` enemy.

Check for memory leaks with:

```bash
valgrind --leak-check=full ./labyrinth map.txt
```
