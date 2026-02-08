// renderer.h
#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL.h>
#include <stdbool.h>

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
} Renderer;

bool renderer_init(Renderer* rend, int width, int height);
void renderer_clear(Renderer* rend);
void renderer_draw_rect(Renderer* rend, const SDL_FRect* rect);
void renderer_present(Renderer* rend);
void renderer_cleanup(Renderer* rend);

#endif