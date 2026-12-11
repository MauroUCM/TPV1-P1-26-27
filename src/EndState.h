#pragma once
#include "GameState.h"
#include "texture.h"

class EndState : public GameState
{
public:
	EndState(SDLApplication* gm, int lev, int scor);

private:
	int _level, _score;
};

