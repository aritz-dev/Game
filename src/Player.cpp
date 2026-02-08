// player.c
#include "Player.h"

void player_init(Player* player, float x, float y, float width, float height) {
    player->rect.x = x;
    player->rect.y = y;
    player->rect.w = width;
    player->rect.h = height;
    player->speed = 200.0f;
}

void player_update(Player* player, const bool* keyStates, float deltaTime) {
    float dirX = (float)(keyStates[SDL_SCANCODE_D] - keyStates[SDL_SCANCODE_A]);
    float dirY = (float)(keyStates[SDL_SCANCODE_S] - keyStates[SDL_SCANCODE_W]);

    if (dirX != 0.0f || dirY != 0.0f) {
        // Normalizar
        float invLength = 1.0f / SDL_sqrtf((dirX * dirX) + (dirY * dirY));
        dirX *= invLength;
        dirY *= invLength;

        // Mover
        float displacement = player->speed * deltaTime;
        player->rect.x += dirX * displacement;
        player->rect.y += dirY * displacement;
    }
}

SDL_FRect player_get_rect(const Player* player) {
    return player->rect;
}