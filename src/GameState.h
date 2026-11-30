#pragma once
#include "game.h"

class GameState
{
public:
	GameState();
	~GameState();

	void render() const;
	void update(float delta);
	void handleEvent(SDL_Event event);

	const Game* getGame() { return game; };

private:
	Game* game;
};

