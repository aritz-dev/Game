#include "State.h"




State State_init() {
	State state = {
		true,600.0f,0.0f,0.0f,0.0f
	};
	return state;
}
void State_update(State* state, SDL_FRect* rect,Time*time ) {
	const bool* key_states = SDL_GetKeyboardState(NULL);
	state->directionX = 0;
	state->directionY = 0;

	state->directionX = (float)key_states[SDL_SCANCODE_D] - (float)key_states[SDL_SCANCODE_A];
	state->directionY = (float)key_states[SDL_SCANCODE_S] - (float)key_states[SDL_SCANCODE_W];

	//4.-Update Game state
	if (state->directionX != 0 || state->directionY != 0) {
		state->valToNormalizeVector = 1.0f / SDL_sqrtf((state->directionX * state->directionX) + (state->directionY * state->directionY)); //K*L=1 -> K=1/L

		state->directionX *= state->valToNormalizeVector;
		state->directionY *= state->valToNormalizeVector;

		float displacement = state->speed * time->deltaTime;
		rect->x += state->directionX * displacement;
		rect->y += state->directionY * displacement;
	}

}