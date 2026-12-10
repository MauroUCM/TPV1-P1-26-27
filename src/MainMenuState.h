#pragma once
#include<iostream>
#include "GameState.h"
#include "texture.h"

class MainMenuState : public GameState
{
public:
	MainMenuState(SDLApplication* gm);

	virtual void render() const;

private:
	void newGame();
	void loadGame();
	void exitGame();

	Texture* _backgr;
};

