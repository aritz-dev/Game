// main.c
#include "Game.h"
#include <stdio.h>

int main(void) {
    Game game;

    if (!game_init(&game)) {
        fprintf(stderr, "Error: Failed to initialize game\n");
        return 1;
    }

    game_run(&game);
    game_cleanup(&game);

    return 0;
}