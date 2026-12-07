#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 25
#define COLS 35
#define MAX_HIST 500

static int grid[ROWS][COLS];
static int history[MAX_HIST][ROWS][COLS];
static int hist_len;
static int hist_pos;
static int generation;
static int wrap_edges;

static void reset_history(void) {
    hist_len = 0;
    hist_pos = 0;
    generation = 0;
}

static int count_neighbors(int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue;
            int ny = y + dy;
            int nx = x + dx;
            if (wrap_edges) {
                if (ny < 0) ny = ROWS - 1;
                if (ny >= ROWS) ny = 0;
                if (nx < 0) nx = COLS - 1;
                if (nx >= COLS) nx = 0;
            }
            if (ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS)
                count += grid[ny][nx];
        }
    }
    return count;
}

static void next_step(void) {
    int next[ROWS][COLS] = {0};
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            int n = count_neighbors(y, x);
            next[y][x] = (n == 3 || (grid[y][x] && n == 2));
        }
    }
    memcpy(grid, next, sizeof grid);
    generation++;
}

static int all_dead(void) {
    for (int y = 0; y < ROWS; y++)
        for (int x = 0; x < COLS; x++)
            if (grid[y][x]) return 0;
    return 1;
}

static int is_looped(void) {
    for (int h = 0; h < hist_len; h++) {
        int index = (hist_pos - hist_len + h + MAX_HIST) % MAX_HIST;
        if (memcmp(history[index], grid, sizeof grid) == 0) return 1;
    }
    return 0;
}

static void save_history(void) {
    memcpy(history[hist_pos], grid, sizeof grid);
    hist_pos = (hist_pos + 1) % MAX_HIST;
    if (hist_len < MAX_HIST) hist_len++;
}

static int undo_step(void) {
    if (hist_len == 0) return 0;
    hist_pos = (hist_pos - 1 + MAX_HIST) % MAX_HIST;
    memcpy(grid, history[hist_pos], sizeof grid);
    hist_len--;
    if (generation > 0) generation--;
    return 1;
}

static void draw(void) {
    printf("\033[2J\033[HGeneration: %d | Edges: %s\n", generation,
           wrap_edges ? "wrap" : "fixed");
    printf("   ");
    for (int x = 0; x < COLS; x++) printf("%d ", x % 10);
    putchar('\n');
    for (int y = 0; y < ROWS; y++) {
        printf("%2d ", y);
        for (int x = 0; x < COLS; x++)
            printf("%s", grid[y][x] ? "##" : ". ");
        putchar('\n');
    }
    fflush(stdout);
}

static const char *stop_reason(void) {
    if (all_dead()) return "All cells are dead.";
    if (is_looped()) return "A repeating state was detected.";
    return NULL;
}

int main(void) {
    srand((unsigned)time(NULL));
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    char line[128];
    const struct timespec delay = {0, 120000000L};
    draw();
    while (1) {
        printf("Enter: step | s: run 100 | u: undo | r: random | c: clear | w: toggle edges | q: quit\n"
               "x y: toggle cell (x=0..34, y=0..24) > ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;

        if (line[0] == 'q') break;
        if (line[0] == 'u') {
            if (undo_step()) draw();
            else puts("Nothing to undo.");
        } else if (line[0] == 'w') {
            wrap_edges = !wrap_edges;
            reset_history();
            draw();
        } else if (line[0] == 'c') {
            memset(grid, 0, sizeof grid);
            reset_history();
            draw();
        } else if (line[0] == 'r') {
            for (int y = 0; y < ROWS; y++)
                for (int x = 0; x < COLS; x++)
                    grid[y][x] = (rand() % 4 == 0);
            reset_history();
            draw();
        } else if (line[0] == '\n' || line[0] == 's') {
            int steps = line[0] == 's' ? 100 : 1;
            for (int i = 0; i < steps; i++) {
                if (stop_reason()) break;
                save_history();
                next_step();
                draw();
                if (stop_reason()) break;
                if (i + 1 < steps) nanosleep(&delay, NULL);
            }
            const char *reason = stop_reason();
            if (reason) printf("Stopped: %s\n", reason);
        } else {
            int x, y;
            char extra;
            if (sscanf(line, "%d %d %c", &x, &y, &extra) == 2 &&
                x >= 0 && x < COLS && y >= 0 && y < ROWS) {
                grid[y][x] = !grid[y][x];
                reset_history();
                draw();
            } else {
                puts("Invalid command or coordinates.");
            }
        }
    }
    return 0;
}
