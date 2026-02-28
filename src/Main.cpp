#include "Render.h"
#include "Event.h"
#include "Time.h"
#include "State.h"

int main()
{
	//======================================
	// INIT
	//======================================
	SDL_Init(SDL_INIT_VIDEO);
	State state=State_init();
	SDL_Window* window = SDL_CreateWindow(NULL, 1000, 1000, SDL_WINDOW_RESIZABLE);
	SDL_Renderer*renderer= SDL_CreateRenderer(window, NULL);
	SDL_FRect rect = { 0.0f,0.0f,100.0f,100.0f };
	SDL_Event event;
	Time time= Time_init(60);

	//======================================
	// LOOP
	//======================================
	while (state.isRunning) {
		//1.-Handle time
		Time_updateTime(&time);
		Time_updateFPS(&time);
		
		//2.- Handle events
		Event_handle(&event, &state.isRunning);
		//3.- Handle State
		State_update(&state,&rect,&time);

		//5.- Render
		Render_render(renderer, &rect);

		Time_limitFPS(&time);
	}
	
	//======================================
	// CLEANUP
	//======================================
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}