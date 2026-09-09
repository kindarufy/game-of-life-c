**English** | [Русский](README.ru.md)

# Game of Life in C

A terminal implementation of **Conway's Game of Life**, a cellular automaton, in C. Developed as a team project at School 21, this repository contains the source code, pattern templates, and original documentation. Official assignments and internal school materials are not published.

## My role

**Team Lead** on the team project.

## Skills demonstrated

- programming in C;
- working with a fixed-size two-dimensional array;
- implementing cellular automaton rules;
- a toroidal grid: neighbor counts wrap around the edges;
- a terminal interface built with `ncurses`;
- interactive simulation speed control;
- loading initial configurations from files;
- building the project with Makefile.

## Features

- start a simulation from a pattern file;
- display generations in the terminal;
- speed controls:
  - `A` — faster;
  - `Z` — slower;
  - `Space` — stop the simulation;
- stop automatically when the grid is empty or stable.

## Demonstration

### Initial configuration

The simulation loads the initial grid state from a template. The example below uses the `Gun` configuration.

![Game of Life — initial Gun configuration](docs/assets/game-of-life-initial-state.png)

### Simulation

During execution, the generation number and current speed are displayed. Use `A` and `Z` to adjust the simulation speed, and `Space` to stop.

![Game of Life — simulation in progress](docs/assets/game-of-life-process.png)

![Game of Life — running simulation](docs/assets/game-of-life-simulation.png)

## Project structure

```text
game-of-life-c/
├── README.md
├── Makefile
├── src/
│   └── game_of_life.c
└── templates/
    ├── Gun.txt
    ├── MWSS.txt
    ├── Pulsar.txt
    ├── Spaceship.txt
    └── Train.txt
```

## Requirements

On Windows, run the project inside WSL (for example, Ubuntu).
Run build commands from the repository root in a WSL terminal.

- GCC or Clang;
- `make`;
- the `ncurses` library.

On Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential libncurses-dev
```

On macOS:

```bash
xcode-select --install
```

## Build

```bash
make
```

After compilation, the executable is available in `build/`:

```text
build/game_of_life
```

## Running the project

Quick start with the `Gun` template:

```bash
make run
```

Run with any template:

```bash
./build/game_of_life templates/Pulsar.txt
```

Use a sufficiently wide terminal, as the grid is `25 x 80`.

## How the algorithm works

At each step, the number of live neighbors is counted for every cell. The classic rules are then applied:

- a live cell survives if it has 2 or 3 live neighbors;
- a live cell dies from underpopulation or overpopulation;
- a dead cell becomes alive if it has exactly 3 live neighbors.

The grid wraps at its edges: the top borders the bottom, and the left borders the right. This makes the simulation continuous and removes the need for special corner-cell cases.

## Project status

The project is complete. Official School 21 assignments, internal materials, and assessment instructions are not included in the public version.
