#include <stdio.h>
#include <windows.h>
#include "common.h"

void drawGame(const Game *g) {
    char screen[H][W + 1];
    COORD home;
    HANDLE console;
    int x;
    int y;
    int i;

    if (g == 0) {
        return;
    }

    for (y = 0; y < H; y++) {
        for (x = 0; x < W; x++) {
            screen[y][x] = ' ';
        }
        screen[y][W] = '\0';
    }

    for (i = 0; i < MAX_ENEMIES; i++) {
        if (g->enemies[i].alive &&
            g->enemies[i].x >= 0 && g->enemies[i].x < W &&
            g->enemies[i].y >= 0 && g->enemies[i].y < H) {
            screen[g->enemies[i].y][g->enemies[i].x] = 'E';
        }
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (g->bullets[i].alive &&
            g->bullets[i].x >= 0 && g->bullets[i].x < W &&
            g->bullets[i].y >= 0 && g->bullets[i].y < H) {
            screen[g->bullets[i].y][g->bullets[i].x] = '*';
        }
    }

    if (g->player.x >= 0 && g->player.x < W &&
        g->player.y >= 0 && g->player.y < H) {
        screen[g->player.y][g->player.x] = 'P';
    }

    home.X = 0;
    home.Y = 0;
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    if (console != INVALID_HANDLE_VALUE) {
        SetConsoleCursorPosition(console, home);
    }

    printf("Score: %-30d\n", g->score);
    for (y = 0; y < H; y++) {
        printf("%s\n", screen[y]);
    }

    if (g->gameOver) {
        printf("%-40s\n", "Game Over - Press R to restart");
    } else {
        printf("%-40s\n", "A/D move  Space fire  Q quit");
    }
    fflush(stdout);
}
