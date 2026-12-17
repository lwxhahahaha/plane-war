#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "common.h"

int main(int argc, char *argv[]) {
    Game game;
    
    initGame(&game);
    printf("skeleton ok, press Q to quit\n");
    
    while (1) {
        if (_kbhit()) {
            int key = _getch();
            if (key == 'q' || key == 'Q') {
                break;
            } else {
                handleKey(&game, key);
            }
        }
        
        if (!game.gameOver) {
            updateGame(&game);
        }
        
        drawGame(&game);
        Sleep(50);
    }
    
    return 0;
}
