#include "EndState.h"
#include "Button.h"
#include "SDLApplication.h"

EndState::EndState(SDLApplication* gm, int lev, int scor) : GameState(gm), _level(lev), _score(scor) {
	// boton para volver al menu principal
	auto* aux = new Button(this, getGame()->getTexture(SDLApplication::LBBACK_MENU),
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
