#pragma once
#include <SDL3/SDL.h>

class EventHandler
{
	virtual void handleEvent(const SDL_Event& event) = 0;
};

