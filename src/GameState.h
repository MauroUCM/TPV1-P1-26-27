#pragma once
#include "game.h"
#include "GameObject.h"

// anticipadas
class EventHandler;

class GameState
{
public:
	GameState();
	~GameState() = default;

	virtual void render() const;
	virtual void update(float delta);
	virtual void handleEvent(const SDL_Event& event);

	const Game* getGame() { return game; };

protected:
	std::list<GameObject*> _gameObjects;
	std::list<EventHandler*> _eventHandlers;

private:
	Game* game;
};

