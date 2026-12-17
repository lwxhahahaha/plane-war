#include "common.h"

void initBullets(Game *g) {
    int i;

    if (g == 0) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        g->bullets[i].x = 0;
        g->bullets[i].y = 0;
        g->bullets[i].alive = 0;
    }
}

void fireBullet(Game *g) {
    int i;

    if (g == 0 || g->gameOver) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].alive) {
            g->bullets[i].x = g->player.x;
            g->bullets[i].y = g->player.y - 1;
            g->bullets[i].alive = 1;
            return;
        }
    }
}

void updateBullets(Game *g) {
    int i;

    if (g == 0) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].alive) {
            continue;
        }

        g->bullets[i].y--;
        if (g->bullets[i].y < 0) {
            g->bullets[i].alive = 0;
        }
    }
}

void checkCollisions(Game *g) {
    int i;
    int j;

    if (g == 0 || g->gameOver) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].alive) {
            continue;
        }

        for (j = 0; j < MAX_ENEMIES; j++) {
            if (g->enemies[j].alive &&
                g->bullets[i].x == g->enemies[j].x &&
                g->bullets[i].y == g->enemies[j].y) {
                g->bullets[i].alive = 0;
                g->enemies[j].alive = 0;
                g->score++;
                break;
            }
        }
    }

    for (j = 0; j < MAX_ENEMIES; j++) {
        if (g->enemies[j].alive &&
            g->enemies[j].x == g->player.x &&
            g->enemies[j].y == g->player.y) {
            g->gameOver = 1;
            return;
        }
    }
}
