#pragma once
#include "GameState.h"
#include "texture.h"

class MainMenuState : public GameState
{
public:
	MainMenuState(SDLApplication* gm);

	void render() const;

private:
	Texture* _backgr;
};

