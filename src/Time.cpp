#include "Time.h"

Time Time_init(float FPS) {
	Time Time = {
	SDL_GetPerformanceCounter(),
	0,
	0,

	0.0f,
	1.0f / (float)SDL_GetPerformanceFrequency(),
	0.0f,
	0.0f,
	1.0f / FPS,

	0.0f,
	0
	};
	return Time;
}

void Time_updateTime(Time* Time) {
	Time->ticksStartOfFrame = SDL_GetPerformanceCounter();
	Time->deltaTime = (float)(Time->ticksStartOfFrame - Time->previousTicks) * Time->ticksToSecond;
	Time->previousTicks = Time->ticksStartOfFrame;
}

void Time_updateFPS(Time* Time) {
	Time->nFrames++;
	Time->sumDeltaTime += Time->deltaTime;

	if (Time->sumDeltaTime >= 1.0f) {
		Time->currentFPS = Time->nFrames / Time->sumDeltaTime;
		printf("FPS: %f\n", Time->currentFPS);
		Time->nFrames = 0;
		Time->sumDeltaTime = 0;
	}
}

void Time_limitFPS(Time*Time) {
	Time->ticksEndOfFrame = SDL_GetPerformanceCounter();
	Time->frameTime = (float)(Time->ticksEndOfFrame - Time->ticksStartOfFrame) * Time->ticksToSecond;
	if (Time->frameTime < Time->TARGET_FRAME_TIME) {
		float delayTime = Time->TARGET_FRAME_TIME - Time->frameTime;
		Uint32 delayMS = (Uint32)(delayTime * 1000.0f);
		SDL_Delay(delayMS);
	}
}