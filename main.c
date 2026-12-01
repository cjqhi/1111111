/*
 * Tetris - Classic Console Tetris in C
 * ====================================
 * A complete, playable Tetris game written in standard C (C99).
 *
 * Features:
 *   - All 7 classic tetrominoes (I, O, T, S, Z, J, L) with rotation
 *   - Move left/right, soft drop, hard drop
 *   - Line clearing with score (multi-line bonus)
 *   - Game-over detection and final score
 *   - Built-in self-test mode (--selftest)
 *
 * Build:   gcc main.c -o tetris
 * Run:     ./tetris
 * Self-test: ./tetris --selftest
 *
 * MIT License
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#ifdef _MSC_VER
#define kbhit _kbhit
#define getch _getch
#endif
#else
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>

static int kbhit(void)
{
    fd_set fds;
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
    return FD_ISSET(STDIN_FILENO, &fds);
}

static int getch(void)
{
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

#define WIDTH  10
#define HEIGHT 20

/* The playfield: 0 = empty, otherwise tetromino type + 1 */
static int board[HEIGHT][WIDTH];

/* Base shapes: 4 cells inside a 4x4 grid, listed as (x, y). */
static const int BASE[7][4][2] = {
    {{0,1},{1,1},{2,1},{3,1}}, /* I */
    {{1,0},{2,0},{1,1},{2,1}}, /* O */
    {{1,0},{0,1},{1,1},{2,1}}, /* T */
    {{1,0},{2,0},{0,1},{1,1}}, /* S */
    {{0,0},{1,0},{1,1},{2,1}}, /* Z */
    {{0,0},{0,1},{1,1},{2,1}}, /* J */
    {{2,0},{0,1},{1,1},{2,1}}  /* L */
};

typedef struct {
    int type;   /* 0..6 index into BASE */
    int rot;    /* 0..3 number of clockwise quarter turns */
    int x;      /* horizontal offset on the board */
    int y;      /* vertical offset on the board (may be negative) */
} Piece;

static Piece cur;
static int score = 0;
static int game_over = 0;

/* Compute the position of cell idx after rot clockwise rotations.
 * Rotation inside a 4x4 grid: (x, y) -> (3 - y, x). */
static void cell_pos(int type, int rot, int idx, int *ox, int *oy)
{
    int x = BASE[type][idx][0];
    int y = BASE[type][idx][1];
    int r;
    for (r = 0; r < rot; ++r) {
        int nx = 3 - y;
        int ny = x;
        x = nx;
        y = ny;
    }
    *ox = x;
    *oy = y;
}

/* Return 1 if the piece can be placed at (px, py). */
static int can_place(int type, int rot, int px, int py)
{
    int i;
    for (i = 0; i < 4; ++i) {
        int cx, cy, bx, by;
        cell_pos(type, rot, i, &cx, &cy);
        bx = px + cx;
        by = py + cy;
        if (bx < 0 || bx >= WIDTH || by >= HEIGHT) return 0;
        if (by >= 0 && board[by][bx] != 0) return 0;
    }
    return 1;
}

/* Write the current piece into the board. */
static void merge(void)
{
    int i;
    for (i = 0; i < 4; ++i) {
        int cx, cy, bx, by;
        cell_pos(cur.type, cur.rot, i, &cx, &cy);
        bx = cur.x + cx;
        by = cur.y + cy;
        if (by >= 0) board[by][bx] = cur.type + 1;
    }
}

/* Remove full rows, return the number of rows removed. */
static int clear_lines(void)
{
    int y, x, lines = 0;
    for (y = HEIGHT - 1; y >= 0; --y) {
        int full = 1;
        for (x = 0; x < WIDTH; ++x) {
            if (board[y][x] == 0) { full = 0; break; }
        }
        if (full) {
            int yy;
            ++lines;
            for (yy = y; yy > 0; --yy)
                for (x = 0; x < WIDTH; ++x)
                    board[yy][x] = board[yy - 1][x];
            for (x = 0; x < WIDTH; ++x) board[0][x] = 0;
            ++y; /* re-check the row that just moved down */
        }
    }
    return lines;
}

/* Spawn a new random piece at the top. */
static void spawn(void)
{
    cur.type = rand() % 7;
    cur.rot = 0;
    cur.x = 3;
    cur.y = -1;
    if (!can_place(cur.type, cur.rot, cur.x, cur.y)) game_over = 1;
}

/* Lock the current piece, clear rows and spawn the next one. */
static void lock_piece(void)
{
    int lines;
    merge();
    lines = clear_lines();
    if (lines > 0) score += lines * lines * 100;
    spawn();
}

/* Render the board and the current piece. */
static void draw(void)
{
    int disp[HEIGHT][WIDTH];
    int x, y, i;
    for (y = 0; y < HEIGHT; ++y)
        for (x = 0; x < WIDTH; ++x)
            disp[y][x] = board[y][x];

    if (!game_over) {
        for (i = 0; i < 4; ++i) {
            int cx, cy, bx, by;
            cell_pos(cur.type, cur.rot, i, &cx, &cy);
            bx = cur.x + cx;
            by = cur.y + cy;
            if (by >= 0 && by < HEIGHT && bx >= 0 && bx < WIDTH)
                disp[by][bx] = cur.type + 1;
        }
    }

#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

    printf("====================================\n");
    printf("            T E T R I S\n");
    printf("====================================\n");
    printf("Score: %d\n\n", score);
    for (y = 0; y < HEIGHT; ++y) {
        printf("|");
        for (x = 0; x < WIDTH; ++x)
            printf("%c", disp[y][x] ? '#' : ' ');
        printf("|\n");
    }
    printf("+--------------------------------+\n");
    printf("  A / D : move       W : rotate\n");
    printf("  S : soft drop      SPACE : hard drop\n");
    printf("  Q : quit\n");
}

/* Self-test: verify every shape in every rotation stays in the 4x4 grid. */
static int selftest(void)
{
    int i, r, j;
    srand(12345);
    for (i = 0; i < 7; ++i) {
        for (r = 0; r < 4; ++r) {
            for (j = 0; j < 4; ++j) {
                int cx, cy;
                cell_pos(i, r, j, &cx, &cy);
                if (cx < 0 || cx > 3 || cy < 0 || cy > 3) {
                    printf("SELFTEST FAIL: shape %d rot %d cell %d = (%d,%d)\n",
                           i, r, j, cx, cy);
                    return 1;
                }
            }
        }
    }
    printf("SELFTEST PASS: all 7 shapes x 4 rotations are in range.\n");
    return 0;
}

int main(int argc, char **argv)
{
    clock_t last, now;
    int ch;
    const int interval = 500; /* milliseconds per automatic drop */

    if (argc > 1 && argv[1][0] == '-')
        return selftest();

    srand((unsigned)time(NULL));
    spawn();
    last = clock();

    while (!game_over) {
        if (kbhit()) {
            ch = getch();
            if (ch == 'q' || ch == 'Q') break;
            if (ch == 'a' || ch == 'A') {
                if (can_place(cur.type, cur.rot, cur.x - 1, cur.y)) cur.x--;
            } else if (ch == 'd' || ch == 'D') {
                if (can_place(cur.type, cur.rot, cur.x + 1, cur.y)) cur.x++;
            } else if (ch == 'w' || ch == 'W') {
                if (cur.type != 1) { /* the O piece looks the same rotated */
                    int nr = (cur.rot + 1) % 4;
                    if (can_place(cur.type, nr, cur.x, cur.y)) cur.rot = nr;
                }
            } else if (ch == 's' || ch == 'S') {
                if (can_place(cur.type, cur.rot, cur.x, cur.y + 1)) {
                    cur.y++;
                    score += 1;
                }
            } else if (ch == ' ') {
                while (can_place(cur.type, cur.rot, cur.x, cur.y + 1)) {
                    cur.y++;
                    score += 2;
                }
                lock_piece();
            }
        }

        now = clock();
        if ((double)(now - last) * 1000.0 / CLOCKS_PER_SEC >= interval) {
            last = now;
            if (can_place(cur.type, cur.rot, cur.x, cur.y + 1)) {
                cur.y++;
            } else {
                lock_piece();
            }
        }
        draw();
    }

    draw();
    printf("\n====================================\n");
    printf("   GAME OVER   |   Final Score: %d\n", score);
    printf("====================================\n");
#ifdef _WIN32
    system("pause");
#endif
    return 0;
}
