#pragma once
#include <SDL3/SDL.H>
#include "Time.h"

typedef struct State {
	bool isRunning;
	const float speed;
	float directionX;
	float directionY;
	float valToNormalizeVector;
}State;

State State_init();
void State_update(State* state, SDL_FRect* rect, Time* time);