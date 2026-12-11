#pragma once
#include "GameState.h"
#include "texture.h"

class PauseState : public GameState
{
public:
	PauseState(SDLApplication* gm);

	void render() const;

private:
	void resumeGame();

};

