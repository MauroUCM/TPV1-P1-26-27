#pragma once
#include <list>
#include <SDL3/SDL.h>

// anticipadas
class EventHandler;
class GameObject;
class SDLApplication;

class GameState
{
public:
	GameState(SDLApplication* gm);
	virtual ~GameState();

	virtual void render() const;
	virtual void update(float delta);
	virtual void handleEvent(const SDL_Event& event);

	SDLApplication* getGame() const { return game; };

protected:
	std::list<GameObject*> _gmObjs;
	std::list<EventHandler*> _eventHdr;

	virtual void clearObjects();

private:
	SDLApplication* game;
};

