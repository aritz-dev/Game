// game.c
#include "Game.h"

bool game_init(Game* game) {
    if (!renderer_init(&game->renderer, 1000, 1000)) {
        return false;
    }

    timer_init(&game->timer);
    player_init(&game->player, 0.0f, 0.0f, 100.0f, 100.0f);
    game->running = true;

    return true;
}

static void game_handle_events(Game* game) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            game->running = false;
        }
    }
}

static void game_update(Game* game) {
    const bool* keyStates = SDL_GetKeyboardState(NULL);
    player_update(&game->player, keyStates, timer_get_delta_time(&game->timer));
}

static void game_render(Game* game) {
    renderer_clear(&game->renderer);

    SDL_FRect playerRect = player_get_rect(&game->player);
    renderer_draw_rect(&game->renderer, &playerRect);

    renderer_present(&game->renderer);
}

void game_run(Game* game) {
    const float TARGET_FRAME_TIME = 1.0f / 144.0f;

    while (game->running) {
        Uint64 frameStart = SDL_GetPerformanceCounter();

        timer_update(&game->timer);
        game_handle_events(game);
        game_update(game);
        game_render(game);

        // Frame limiting
        Uint64 frameEnd = SDL_GetPerformanceCounter();
        float frameTime = (float)(frameEnd - frameStart) / game->timer.frequency;
        if (frameTime < TARGET_FRAME_TIME) {
            SDL_Delay((Uint32)((TARGET_FRAME_TIME - frameTime) * 1000.0f));
        }
    }
}

void game_cleanup(Game* game) {
    renderer_cleanup(&game->renderer);
}