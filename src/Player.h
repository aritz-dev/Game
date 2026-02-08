// player.h
#ifndef PLAYER_H
#define PLAYER_H

#include <SDL3/SDL.h>

typedef struct {
    SDL_FRect rect;
    float speed;
} Player;

void player_init(Player* player, float x, float y, float width, float height);
void player_update(Player* player, const bool* keyStates, float deltaTime);
SDL_FRect player_get_rect(const Player* player);

#endif