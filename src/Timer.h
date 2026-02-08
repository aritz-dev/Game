// timer.h
#ifndef TIMER_H
#define TIMER_H

#include <SDL3/SDL.h>

typedef struct {
    Uint64 frequency;
    double ticksToSeconds;
    Uint64 previousTicks;
    float deltaTime;

    // FPS counter
    int frameCount;
    float sumDeltaTime;
    float currentFPS;
} Timer;

void timer_init(Timer* timer);
void timer_update(Timer* timer);
float timer_get_delta_time(const Timer* timer);
float timer_get_fps(const Timer* timer);

#endif