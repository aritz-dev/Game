// renderer.c
#include "Renderer.h"

bool renderer_init(Renderer* rend, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    rend->window = SDL_CreateWindow(NULL, width, height, SDL_WINDOW_RESIZABLE);
    if (!rend->window) return false;

    rend->renderer = SDL_CreateRenderer(rend->window, NULL);
    if (!rend->renderer) return false;

    return true;
}

void renderer_clear(Renderer* rend) {
    SDL_SetRenderDrawColor(rend->renderer, 100, 100, 100, 255);
    SDL_RenderClear(rend->renderer);
}

void renderer_draw_rect(Renderer* rend, const SDL_FRect* rect) {
    SDL_SetRenderDrawColor(rend->renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(rend->renderer, rect);
}

void renderer_present(Renderer* rend) {
    SDL_RenderPresent(rend->renderer);
}

void renderer_cleanup(Renderer* rend) {
    SDL_DestroyRenderer(rend->renderer);
    SDL_DestroyWindow(rend->window);
    SDL_Quit();
}