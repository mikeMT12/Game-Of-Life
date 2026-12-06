#include <stdio.h>
#include <stdlib.h>

#define ROWS 25
#define COLS 35
#define CELL 20
#define MAX_HIST 500

int grid[ROWS][COLS] = {0};
int history[MAX_HIST][ROWS][COLS];
int hist_len = 0;


int count_neighbors(int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue;

            int ny = y + dy;
            int nx = x + dx;
            if (ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}

void next_step() {
    int next[ROWS][COLS] = {0};

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            int n = count_neighbors(y, x);

            if (grid[y][x] == 1 && (n == 2 || n == 3)) next[y][x] = 1;
            if (grid[y][x] == 0 && n == 3)              next[y][x] = 1;
        }
    }

    for (int y = 0; y < ROWS; y++)
        for (int x = 0; x < COLS; x++)
            grid[y][x] = next[y][x];
}

int all_dead() {
    for (int y = 0; y < ROWS; y++)
        for (int x = 0; x < COLS; x++)
            if (grid[y][x] == 1) return 0;
    return 1;
}

int is_looped() {
    for (int h = 0; h < hist_len; h++) {
        int same = 1;
        for (int y = 0; y < ROWS; y++) {
            for (int x = 0; x < COLS; x++) {
                if (history[h][y][x] != grid[y][x]) {
                    same = 0;
                    break;
                }
            }
            if (!same) break;
        }
        if (same) return 1;
    }
    return 0;
}

void save_history() {
    if (hist_len >= MAX_HIST) return;
    for (int y = 0; y < ROWS; y++)
        for (int x = 0; x < COLS; x++)
            history[hist_len][y][x] = grid[y][x];
    hist_len++;
}

