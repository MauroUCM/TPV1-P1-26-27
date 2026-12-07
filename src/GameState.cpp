#include "GameState.h"
#include "GameObject.h"
#include "game.h"

GameState::GameState(Game* gm) : game(gm) {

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
	for (GameObject* obj : _gmObjs)
		obj->update(delta);
}

void GameState::clearObjects() {
	for (GameObject* obj : _gmObjs) {
		delete obj;
	}

	_gmObjs.clear();
}

void GameState::handleEvent(const SDL_Event& event) {

}
