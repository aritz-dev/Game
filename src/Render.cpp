#include "Render.h"

void Render_render(SDL_Renderer* renderer, SDL_FRect* rect) {
	SDL_SetRenderDrawColor(renderer, 100, 100, 100, 100);
	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, rect);

	SDL_RenderPresent(renderer);
}