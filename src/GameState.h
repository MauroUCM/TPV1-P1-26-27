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
	virtual ~GameState();

	virtual void render() const;
	virtual void update(float delta);
	virtual void handleEvent(const SDL_Event& event);

	Game* getGame() const { return game; };

protected:
	std::list<GameObject*> _gmObjs;
	std::list<EventHandler*> _eventHandlers;

	virtual void clearObjects();

private:
	Game* game;
};

