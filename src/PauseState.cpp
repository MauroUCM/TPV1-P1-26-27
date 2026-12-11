#include "PauseState.h"
#include "SDLApplication.h"
#include "Button.h"

PauseState::PauseState(SDLApplication* gm) : GameState(gm) {
	// boton para continuar
	auto* aux = new Button(this, getGame()->getTexture(SDLApplication::LBCONTINUE),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 2 });
	aux->connect([this]() {resumeGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para guardar TODO
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBSAVE),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 4 });
	aux->connect([this]() {getGame()->saveGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para cargar partida TODO
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBLOAD),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 5 });
	aux->connect([this]() {getGame()->loadGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para volver al menu principal
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBBACK_MENU),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 7 });
	aux->connect([this]() {getGame()->backToMenu(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para salir del juego
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBEXIT),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 8 });
	aux->connect([this]() {getGame()->exitGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);
}

void PauseState::render() const {
	GameState::render();
}

void PauseState::resumeGame() {
	getGame()->popState();
}
