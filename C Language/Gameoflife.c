// ...existing code...
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
static void msleep(unsigned int ms) { Sleep(ms); }
#else
#include <unistd.h>
static void msleep(unsigned int ms) { usleep(ms * 1000); }
#endif

static inline int idx(int r, int c, int cols) { return r * cols + c; }

static int *alloc_grid(int rows, int cols)
{
    int *g = malloc(sizeof(int) * rows * cols);
    if (g) memset(g, 0, sizeof(int) * rows * cols);
    return g;
}

static void free_grid(int *g) { free(g); }

static void randomize_grid(int *g, int rows, int cols, double prob, unsigned int seed)
{
    if (seed != 0) srand(seed);
    else srand((unsigned)time(NULL));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            double v = rand() / (RAND_MAX + 1.0);
            g[idx(r,c,cols)] = (v < prob) ? 1 : 0;
        }
    }
}

static int count_neighbors(const int *g, int rows, int cols, int r, int c, int wrap)
{
    int cnt = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int rr = r + dr, cc = c + dc;
            if (wrap) {
                if (rr < 0) rr += rows;
                else if (rr >= rows) rr -= rows;
                if (cc < 0) cc += cols;
                else if (cc >= cols) cc -= cols;
                cnt += g[idx(rr, cc, cols)];
            } else {
                if (rr >= 0 && rr < rows && cc >= 0 && cc < cols)
                    cnt += g[idx(rr, cc, cols)];
            }
        }
    }
    return cnt;
}

static void step(const int *src, int *dst, int rows, int cols, int wrap)
{
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int n = count_neighbors(src, rows, cols, r, c, wrap);
            int alive = src[idx(r,c,cols)];
            dst[idx(r,c,cols)] = (alive ? (n == 2 || n == 3) : (n == 3)) ? 1 : 0;
        }
    }
}

static void print_grid(const int *g, int rows, int cols)
{
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            putchar(g[idx(r,c,cols)] ? 'O' : '.');
        }
        putchar('\n');
    }
}

static int compare_grids(const int *a, const int *b, int rows, int cols)
{
    return memcmp(a, b, sizeof(int) * rows * cols) == 0;
}

/* Small test-suite suitable for automated runs.
   Tests: blinker oscillator and 2x2 block stability.
   Returns 1 if all tests pass, 0 otherwise.
*/
static int run_tests(void)
{
    int ok = 1;

    /* Blinker (3x3) */
    int rows = 3, cols = 3;
    int *a = alloc_grid(rows, cols);
    int *b = alloc_grid(rows, cols);
    if (!a || !b) { ok = 0; goto blinker_done; }

    /* horizontal blinker */
    a[idx(1,0,cols)] = 1; a[idx(1,1,cols)] = 1; a[idx(1,2,cols)] = 1;
    step(a, b, rows, cols, 0); /* no wrap */
    int expected1[9] = {
        0,1,0,
        0,1,0,
        0,1,0
    };
    if (!compare_grids(b, expected1, rows, cols)) ok = 0;
    /* step again -> original */
    step(b, a, rows, cols, 0);
    int expected0[9] = {
        0,0,0,
        1,1,1,
        0,0,0
    };
    if (!compare_grids(a, expected0, rows, cols)) ok = 0;

blinker_done:
    free_grid(a);
    free_grid(b);

    /* Block (4x4) stable */
    rows = 4; cols = 4;
    int *g1 = alloc_grid(rows, cols);
    int *g2 = alloc_grid(rows, cols);
    if (!g1 || !g2) { ok = 0; goto block_done; }

    g1[idx(1,1,cols)] = 1; g1[idx(1,2,cols)] = 1;
    g1[idx(2,1,cols)] = 1; g1[idx(2,2,cols)] = 1;
    step(g1, g2, rows, cols, 0);
    if (!compare_grids(g1, g2, rows, cols)) ok = 0;

block_done:
    free_grid(g1);
    free_grid(g2);

    return ok;
}

static void usage(const char *argv0)
{
    printf("Usage: %s [--test] [-r rows] [-c cols] [-s seed] [-p prob] [-n steps] [-w]\n", argv0);
    printf("  --test       run small automated tests and exit\n");
    printf("  -r rows      rows (default 20)\n");
    printf("  -c cols      cols (default 60)\n");
    printf("  -s seed      random seed (0 = time)\n");
    printf("  -p prob      initial alive probability (0..1, default 0.2)\n");
    printf("  -n steps     generations to run (default 100)\n");
    printf("  -w           disable wrap (edges are dead)\n    ");
}

int main(int argc, char **argv)
{
    int rows = 20, cols = 60, steps = 100, wrap = 1;
    double prob = 0.2;
    unsigned int seed = 0;
    int do_test = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--test") == 0) { do_test = 1; continue; }
        if (strcmp(argv[i], "-r") == 0 && i+1 < argc) { rows = atoi(argv[++i]); continue; }
        if (strcmp(argv[i], "-c") == 0 && i+1 < argc) { cols = atoi(argv[++i]); continue; }
        if (strcmp(argv[i], "-s") == 0 && i+1 < argc) { seed = (unsigned)atoi(argv[++i]); continue; }
        if (strcmp(argv[i], "-p") == 0 && i+1 < argc) { prob = atof(argv[++i]); continue; }
        if (strcmp(argv[i], "-n") == 0 && i+1 < argc) { steps = atoi(argv[++i]); continue; }
        if (strcmp(argv[i], "-w") == 0) { wrap = 0; continue; }
        usage(argv[0]);
        return 1;
    }

    if (do_test) {
        int ok = run_tests();
        if (ok) {
            printf("All tests passed.\n");
            return 0;
        } else {
            printf("Some tests failed.\n");
            return 1;
        }
    }

    if (rows <= 0 || cols <= 0) { usage(argv[0]); return 1; }

    int *cur = alloc_grid(rows, cols);
    int *next = alloc_grid(rows, cols);
    if (!cur || !next) { fprintf(stderr, "Allocation failed\n"); return 2; }

    randomize_grid(cur, rows, cols, prob, seed);

    for (int gen = 0; gen < steps; ++gen) {
        /* simple clear screen (works in many terminals) */
        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif

        printf("Generation %d\n", gen);
        print_grid(cur, rows, cols);
        step(cur, next, rows, cols, wrap);

        /* swap */
        int *tmp = cur; cur = next; next = tmp;

        msleep(200);
    }

    free_grid(cur);
    free_grid(next);
    return 0;
}