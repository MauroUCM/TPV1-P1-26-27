#include "GameState.h"
#include "GameObject.h"
#include "EventHandler.h"
#include "SDLApplication.h"

GameState::GameState(SDLApplication* gm) : game(gm) {

}

GameState::~GameState() {
	for (GameObject* obj : _gmObjs)
		delete obj;
}

void GameState::render() const {
	for (GameObject* obj : _gmObjs)
		obj->render();
}

void GameState::update(float delta) {
	for (auto updt = _gmObjs.begin(); updt != _gmObjs.end(); ) {
		if (!(*updt)->update(delta)) {
			delete* updt;
			updt = _gmObjs.erase(updt);
		}
		else updt++;
	}
}

void GameState::clearObjects() {
	for (GameObject* obj : _gmObjs)
		delete obj;

	_gmObjs.clear();
	_eventHdr.clear();
}

void GameState::handleEvent(const SDL_Event& event) {
	for (auto* evHdr : _eventHdr)
		evHdr->handleEvent(event);
}
