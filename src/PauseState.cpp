#include "PauseState.h"
#include "SDLApplication.h"
#include "Button.h"

PauseState::PauseState(SDLApplication* gm) : GameState(gm) {
	_fileDlg = new FileDialog(this, "");

	// boton para continuar
	auto* aux = new Button(this, getGame()->getTexture(SDLApplication::LBCONTINUE),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 2 });
	aux->connect([this]() {resumeGame(); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para guardar partida (no consigo hacerlo)
	aux = new Button(this, getGame()->getTexture(SDLApplication::LBSAVE),
		{ SDLApplication::WINDOW_WIDTH / 2 , (SDLApplication::WINDOW_HEIGHT / 10) * 4 });
	aux->connect([this]() {_fileDlg->saveFile([this](std::string fl) { getGame()->saveGame(fl); }); });
	_gmObjs.push_back(aux);
	_eventHdr.push_back(aux);

	// boton para cargar partida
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

PauseState::~PauseState() {
	delete _fileDlg;
}

void PauseState::render() const {
	GameState::render();
}

void PauseState::update(float delta){
	GameState::update(delta);
	_fileDlg->update(delta);
}

void PauseState::resumeGame() {
	getGame()->popState();
}
