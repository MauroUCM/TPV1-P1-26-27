#include "MainMenuState.h"
#include "SDLApplication.h"
#include "PlayState.h"
#include "Button.h"

MainMenuState::MainMenuState(SDLApplication* gm) : GameState(gm){
	_backgr = gm->getTexture(SDLApplication::BACKGROUND);

	// boton para partida nueva
	auto* aux = new Button(this, getGame()->getTexture(SDLApplication::LBNEW_GAME), 
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 4 });
	aux->connect([this]() {newGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para cargar partida
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBLOAD), 
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 5 });
	aux->connect([this]() {loadGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para salir del juego
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBEXIT), 
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 7 });
	aux->connect([this]() {exitGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);
}

void MainMenuState::render() const {
	_backgr->render();

	GameState::render();
}

void MainMenuState::newGame() {
	getGame()->replaceState(new PlayState(getGame(), true));
}

void MainMenuState::loadGame() {
	getGame()->replaceState(new PlayState(getGame(), false));
}

void MainMenuState::exitGame() { 
	getGame()->popState(); 
}
