// timer.c
#include "Timer.h"
#include <stdio.h>

void timer_init(Timer* timer) {
    timer->frequency = SDL_GetPerformanceFrequency();
    timer->ticksToSeconds = 1.0 / (double)timer->frequency;
    timer->previousTicks = SDL_GetPerformanceCounter();
    timer->deltaTime = 0.0f;
    timer->frameCount = 0;
    timer->sumDeltaTime = 0.0f;
    timer->currentFPS = 0.0f;
}

void timer_update(Timer* timer) {
    Uint64 currentTicks = SDL_GetPerformanceCounter();
    timer->deltaTime = (float)((currentTicks - timer->previousTicks) * timer->ticksToSeconds);
    timer->previousTicks = currentTicks;

    // FPS counter
    timer->frameCount++;
    timer->sumDeltaTime += timer->deltaTime;
    if (timer->sumDeltaTime >= 1.0f) {
        timer->currentFPS = timer->frameCount / timer->sumDeltaTime;
        printf("FPS: %.2f\n", timer->currentFPS);
        timer->frameCount = 0;
        timer->sumDeltaTime = 0.0f;
    }
}

float timer_get_delta_time(const Timer* timer) {
    return timer->deltaTime;
}

float timer_get_fps(const Timer* timer) {
    return timer->currentFPS;
}