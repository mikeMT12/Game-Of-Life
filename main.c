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

void draw(SDL_Renderer *ren, int paused) {
    SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
    SDL_RenderClear(ren);

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            SDL_Rect r = { x * CELL, y * CELL, CELL - 1, CELL - 1 };

            if (grid[y][x] == 1) {
                if (paused) SDL_SetRenderDrawColor(ren, 80, 180, 255, 255);
                else        SDL_SetRenderDrawColor(ren, 0, 220, 100, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 45, 45, 45, 255);
            }
            SDL_RenderFillRect(ren, &r);
        }
    }
    SDL_RenderPresent(ren);
}

int main() {
    grid[1][2] = 1; grid[2][3] = 1;
    grid[3][1] = 1; grid[3][2] = 1; grid[3][3] = 1;

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *win = SDL_CreateWindow(
        "Жизнь | Клик - рисовать | ПРОБЕЛ - старт/пауза | C - очистить | R - случайно",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        COLS * CELL, ROWS * CELL, 0
    );
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;
    int paused = 1;
    int timer = 0;

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;

            if (e.type == SDL_MOUSEBUTTONDOWN) {
                int x = e.button.x / CELL;
                int y = e.button.y / CELL;
                grid[y][x] = !grid[y][x];
                hist_len = 0;
            }

            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_ESCAPE) running = 0;
                if (e.key.keysym.sym == SDLK_SPACE)  paused = !paused;

                if (e.key.keysym.sym == SDLK_c) {
                    for (int y = 0; y < ROWS; y++)
                        for (int x = 0; x < COLS; x++) grid[y][x] = 0;
                    hist_len = 0;
                    paused = 1;
                }

                if (e.key.keysym.sym == SDLK_r) {
                    for (int y = 0; y < ROWS; y++)
                        for (int x = 0; x < COLS; x++) grid[y][x] = (rand() % 4 == 0);
                    hist_len = 0;
                    paused = 1;
                }
            }
        }

        timer++;
        if (!paused && timer % 6 == 0) {
            if (all_dead() || is_looped()) {
                printf("Игра остановлена (все умерли или цикл)!\n");
                paused = 1;
            } else {
                save_history();
                next_step();
            }
        }

        draw(ren, paused);
        SDL_Delay(20);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}