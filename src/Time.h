#pragma once
#include <cstdio>
#include <SDL3/SDL.h>

typedef struct Time {
	Uint64 previousTicks;
	Uint64 ticksStartOfFrame;
	Uint64 ticksEndOfFrame;

	float deltaTime;
	float ticksToSecond;
	float frameTime;
	float sumDeltaTime;
	const float TARGET_FRAME_TIME;

	float currentFPS;
	int nFrames;
}Time;
Time Time_init(float FPS);
void Time_updateTime(Time* Time);
void Time_updateFPS(Time* Time);
void Time_limitFPS(Time* Time);