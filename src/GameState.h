#pragma once
#include <list>
#include <SDL3/SDL.h>

// anticipadas
class EventHandler;
class GameObject;
class Game;

class GameState
{
public:
	GameState(Game* gm);
	virtual ~GameState() = default;

	virtual void render() const;
	virtual void update(float delta);
	virtual void handleEvent(const SDL_Event& event);

	Game* getGame() const { return game; };

protected:
	std::list<GameObject*> _gameObjects;
	std::list<EventHandler*> _eventHandlers;

private:
	Game* game;
};

