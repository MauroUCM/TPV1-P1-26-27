#include "GameState.h"
#include "GameObject.h"
#include "game.h"

GameState::GameState(Game* gm) : game(gm) {

}

void GameState::render() const {
	for (GameObject* obj : _gameObjects)
		obj->render();
}

void GameState::update(float delta) {
	for (GameObject* obj : _gameObjects)
		obj->update(delta);
}

void GameState::handleEvent(const SDL_Event& event) {

}
