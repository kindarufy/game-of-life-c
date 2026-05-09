#define _DEFAULT_SOURCE

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ROWS 25
#define COLS 80
#define DEFAULT_DELAY 300000
#define MIN_DELAY 50000
#define MAX_DELAY 1000000

int count_neighbors(int rows, int cols, const int grid[rows][cols], int row, int col);
void next_generation(int rows, int cols, int current[rows][cols], int next[rows][cols]);
int get_next_cell_state(int live, int neighbors);
int is_empty(int rows, int cols, const int grid[rows][cols]);
int is_stable(int rows, int cols, const int grid1[rows][cols], const int grid2[rows][cols]);
int load_grid(const char *filename, int grid[ROWS][COLS]);

int main(int argc, char *argv[]) {
    int grid[ROWS][COLS] = {0};
    int next_grid[ROWS][COLS] = {0};
    int delay = DEFAULT_DELAY;
    int generation = 0;
    int running = 1;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <template-file>\n", argv[0]);
        return 1;
    }

    if (!load_grid(argv[1], grid)) {
        fprintf(stderr, "Error: cannot read template file: %s\n", argv[1]);
        return 1;
    }

    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    curs_set(0);
    clear();

    mvprintw(0, 0, "GAME OF LIFE - GENERATION 0");
    mvprintw(1, 0, "Template: %s", argv[1]);
    mvprintw(2, 0, "Press ENTER to start simulation");

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mvprintw(i + 4, j * 2, grid[i][j] ? "O" : ".");
        }
    }
    refresh();

    int ch = 0;
    do {
        ch = getch();
    } while (ch != '\n');

    generation = 1;

    while (running) {
        if (is_empty(ROWS, COLS, grid)) {
            running = 0;
            break;
        }

        next_generation(ROWS, COLS, grid, next_grid);
        if (is_stable(ROWS, COLS, grid, next_grid)) {
            running = 0;
            break;
        }

        clear();
        mvprintw(0, 0, "GENERATION %d", generation);
        mvprintw(1, 0, "Speed: %.1f FPS", 1000000.0 / delay);
        mvprintw(2, 0, "Controls: A - faster, Z - slower, SPACE - quit");

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                mvprintw(i + 4, j * 2, next_grid[i][j] ? "O" : ".");
            }
        }

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                grid[i][j] = next_grid[i][j];
            }
        }

        generation++;
        refresh();

        int elapsed = 0;
        while (elapsed < delay) {
            usleep(10000);
            elapsed += 10000;

            int c = getch();
            if (c != ERR) {
                if (c == ' ') {
                    running = 0;
                    break;
                } else if (c == 'a' || c == 'A') {
                    delay /= 2;
                    if (delay < MIN_DELAY) delay = MIN_DELAY;
                } else if (c == 'z' || c == 'Z') {
                    delay *= 2;
                    if (delay > MAX_DELAY) delay = MAX_DELAY;
                }
            }
        }
    }

    clear();
    mvprintw(0, 0, "Game Over!");
    mvprintw(1, 0, "Total generations: %d", generation - 1);
    mvprintw(2, 0, "Reason: %s", is_empty(ROWS, COLS, grid) ? "all cells died" : "stable state reached or stopped");
    mvprintw(4, 0, "Press any key to exit...");
    refresh();

    nodelay(stdscr, FALSE);
    getch();
    endwin();

    return 0;
}

int load_grid(const char *filename, int grid[ROWS][COLS]) {
    int ok = 1;
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        ok = 0;
    }

    for (int i = 0; ok && i < ROWS; i++) {
        for (int j = 0; ok && j < COLS; j++) {
            int value = 0;
            if (fscanf(file, "%d", &value) != 1) {
                ok = 0;
            } else {
                grid[i][j] = value != 0;
            }
        }
    }

    if (file != NULL) {
        fclose(file);
    }

    return ok;
}

void next_generation(int rows, int cols, int current[rows][cols], int next[rows][cols]) {
    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < cols; y++) {
            int neighbors = count_neighbors(rows, cols, current, x, y);
            next[x][y] = get_next_cell_state(current[x][y], neighbors);
        }
    }
}

int get_next_cell_state(int live, int neighbors) {
    if (live) {
        return (neighbors == 2 || neighbors == 3) ? 1 : 0;
    }
    return neighbors == 3 ? 1 : 0;
}

int count_neighbors(int rows, int cols, const int grid[rows][cols], int row, int col) {
    int count = 0;

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (!(dr == 0 && dc == 0)) {
                int r = (row + dr + rows) % rows;
                int c = (col + dc + cols) % cols;
                count += grid[r][c];
            }
        }
    }

    return count;
}

int is_empty(int rows, int cols, const int grid[rows][cols]) {
    int sum = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            sum += grid[i][j];
        }
    }

    return sum == 0;
}

int is_stable(int rows, int cols, const int grid1[rows][cols], const int grid2[rows][cols]) {
    int stable = 1;

    for (int i = 0; stable && i < rows; i++) {
        for (int j = 0; stable && j < cols; j++) {
            if (grid1[i][j] != grid2[i][j]) {
                stable = 0;
            }
        }
    }

    return stable;
}
