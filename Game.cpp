#include <stdio.h>
#include <SDL3/SDL.h>

int main()
{
	//======================================
	// INIT
	//======================================
	//1.- Init variables

	const float speed = 200.0f;
	float directionX = 0.0f;
	float directionY = 0.0f;
	float lengthVector = 0.0f;

	//2.- Init libraries
	SDL_Init(SDL_INIT_VIDEO);

	//3.- Create Window & renderer
	SDL_Window* window = SDL_CreateWindow(NULL, 1000, 1000, SDL_WINDOW_RESIZABLE);
	SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

	//4.-Init Structs
	SDL_FRect rect = { 0.0f,0.0f,100.0f,100.0f };
	SDL_Event event;

	// 5.- Init timers and time varibales
	Uint64 previousTicks = SDL_GetPerformanceCounter();//ticks
	Uint64 ticksStartOfFrame = 0;
	float deltaTime = 0;
	Uint64 frequency = SDL_GetPerformanceFrequency(); //ticks/seg

	int nFrames = 0;
	float sumDeltaTime = 0.0f;
	float currentFPS = 0.0f;

	const float TARGET_FRAME_TIME = 1.0f / 144.0f;
	Uint64 ticksEndOfFrame = 0;
	float frameTime = 0.0f;
	const double ticksToSeconds = 1.0 / (double)frequency;

	//======================================
	// LOOP
	//======================================
	while (true) {
		//1.-Handle time
		ticksStartOfFrame = SDL_GetPerformanceCounter();
		deltaTime = (float)(ticksStartOfFrame - previousTicks) * ticksToSeconds;
		previousTicks = ticksStartOfFrame;

		nFrames++;
		sumDeltaTime += deltaTime;

		if (sumDeltaTime >= 1.0f) {
			currentFPS = nFrames / sumDeltaTime;
			printf("FPS: %f\n", currentFPS);
			nFrames = 0;
			sumDeltaTime = 0;
		}

		//2.- Handle events
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
				goto CLEANUP;
				break;
			}
		}
		//3.- Handle State
		const bool* key_states = SDL_GetKeyboardState(NULL);
		directionX = 0;
		directionY = 0;

		directionX = key_states[SDL_SCANCODE_D] - key_states[SDL_SCANCODE_A];
		directionY = key_states[SDL_SCANCODE_S] - key_states[SDL_SCANCODE_W];


		//4.-Update Game state

		if (directionX != 0.0f || directionY != 0.0f) {
			float inverseSquareRoot = 1.0f / SDL_sqrtf((directionX * directionX) + (directionY * directionY));
			directionX *= inverseSquareRoot;
			directionY *= inverseSquareRoot;

			float displacement = speed * deltaTime;
			rect.x += directionX * displacement;
			rect.y += directionY * displacement;
		}


		//5.- Render
		SDL_SetRenderDrawColor(renderer, 100, 100, 100, 100);
		SDL_RenderClear(renderer);

		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		SDL_RenderFillRect(renderer, &rect);

		SDL_RenderPresent(renderer);

		ticksEndOfFrame = SDL_GetPerformanceCounter();
		frameTime = (float)(ticksEndOfFrame - ticksStartOfFrame) / frequency;
		if (frameTime < TARGET_FRAME_TIME) {
			float delayTime = TARGET_FRAME_TIME - frameTime;
			Uint32 delayMS = (Uint32)(delayTime * 1000.0f);
			SDL_Delay(delayMS);
		}
	}


CLEANUP:
	//======================================
	// CLEANUP
	//======================================
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}