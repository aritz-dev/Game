// game.h
#ifndef GAME_H
#define GAME_H

#include "renderer.h"
#include "timer.h"
#include "player.h"
#include <stdbool.h>

typedef struct {
    Renderer renderer;
    Timer timer;
    Player player;
    bool running;
} Game;

bool game_init(Game* game);
void game_run(Game* game);
void game_cleanup(Game* game);

#endif