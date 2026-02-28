#include "Event.h"

void Event_handle(SDL_Event* event, bool* isRunning) {
	while (SDL_PollEvent(event)) {
		switch (event->type) {
		case SDL_EVENT_QUIT:
			*isRunning = false;
			break;
		}
	}
}
