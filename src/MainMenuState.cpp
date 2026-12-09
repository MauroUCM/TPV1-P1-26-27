#include "MainMenuState.h"
#include "SDLApplication.h"

MainMenuState::MainMenuState(SDLApplication* gm) : GameState(gm){
	_backgr = gm->getTexture(SDLApplication::BACKGROUND);
}

void MainMenuState::render() const {
	_backgr->render();

	GameState::render();
}
