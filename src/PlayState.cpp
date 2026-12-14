#include "PlayState.h"
#include <string>
#include <SDL3_image/SDL_image.h>
#include <fstream>
#include <filesystem>
#include "texture.h"
#include "SceneObject.h"

#include "EndState.h"
#include "InfoBar.h"
#include "Balloon.h"
#include "Bow.h"
#include "Arrow.h"
#include "Butterfly.h"
#include "Reward.h"

constexpr const char* LEVEL_ROOT = "../assets/levels/";
constexpr const char* QUICK_SAVE_LOC = "../quicksave.txt";

PlayState::PlayState(SDLApplication* gm, bool isNewGame) : GameState(gm), exit(false) {
	// Inicializacion de variables internas
	rndGenerator = std::mt19937_64(std::random_device()());
	lastUpdate = SDL_GetTicks();
	balElapsed = 0;
	mustDelBfr = 0;

	_fileDlg = new FileDialog(this, " ");

	// Lectura del archivo y carga el nivel
	if (isNewGame) loadFLevel(1);
	else _fileDlg->openFile([this](std::string fl) { loadFile(fl); });
}

PlayState::~PlayState() {
	delete _fileDlg;
}

void PlayState::update(const float delta) {
	GameState::update(delta);
	_fileDlg->update(delta);

	// generación de globos
	balElapsed += delta;
	if (balElapsed >= balDelay) addRndBalloon();

	// comprueba si es el final del juego
	if (mustDelBfr <= 0) {
		if (nArrows <= 0 || (btflyEndgame && currentBtfly <= 0)) {
			exit = true;
		}
		else if (score >= goal && goalEndgame) {
			exit = loadNextLevel();
		}
	}
	if (mustLoadNextLev && goalEndgame) exit = loadNextLevel();

	if (exit) {
		std::cout << std::format("You got up to level {}!\n", curLevel);
		std::cout << std::format("FINAL TOTAL SCORE: {}\n", totalScore + score);

		getGame()->replaceState(new EndState(getGame(), curLevel, score));
	}

	lastUpdate = SDL_GetTicks();
}

void PlayState::handleEvent(const SDL_Event& event) {
	GameState::handleEvent(event);

	// eventos del estado
	if (event.type == SDL_EVENT_KEY_DOWN) {
		switch (event.key.key)
		{
		case SDLK_ESCAPE:
			getGame()->pauseGame();
			break;
		}

		if (event.key.mod & SDL_KMOD_CTRL) {
			switch (event.key.key)
			{
			case SDLK_O:
				quickLoad();
				break;
			case SDLK_S:
				quickSave();
				break;
			}
		}
	}
}

bool PlayState::checkCollision(const Rectangle& rect) {
	for (auto* col : _scObjs) if (col->hit(rect)) return true;
	return false;
}

void PlayState::addRndBalloon() {
	addObject(new Balloon(
		this,
		Vector2D(
			(float)std::uniform_int_distribution<int>(SDLApplication::WINDOW_WIDTH / 3.0f, SDLApplication::WINDOW_WIDTH - BOW_SIZE)(rndGenerator),
			(float)SDLApplication::WINDOW_HEIGHT),
		-(float)std::uniform_int_distribution<int>(1, 5)(rndGenerator),
		std::uniform_int_distribution<int>(0, 6)(rndGenerator)));

	balElapsed = 0;
}

void PlayState::addRndButterfly() {
	addObject(new Butterfly(
		this,
		Vector2D(
			(float)std::uniform_int_distribution<int>(0, SDLApplication::WINDOW_WIDTH - BTF_SIZE)(rndGenerator),
			(float)std::uniform_int_distribution<int>(0, SDLApplication::WINDOW_HEIGHT - BTF_SIZE)(rndGenerator))));
}

void PlayState::spawnArrow(const Vector2D<float>& pos) {
	nArrows--;
	addObject(new Arrow(this, pos, DEFAULT_ARROW_SPEED));
}

void PlayState::loadFLevel(int lev) {
	clearObjects();

	curLevel = lev;
	totalScore += score;
	score = 0;
	btflyEndgame = false;
	currentBtfly = 0;
	balSpeed = DEFAULT_BALLOON_SPEED;
	goal = 0;
	goalEndgame = false;
	mustLoadNextLev = false;

	// Lectura del archivo
	try {
		std::ifstream levelIn;
		std::string fileName = (std::string)LEVEL_ROOT + std::to_string(lev) + ".txt",
			key;
		int aux;

		levelIn.open(fileName);
		if (!levelIn.is_open()) throw "Level file not found.";
		while (levelIn >> key) {
			if (key == "arrows") {			// numero de flechas
				levelIn >> aux;
				nArrows = aux;
			}
			else if (key == "baldelay") {	// tiempo entre globos
				levelIn >> aux;
				balDelay = aux;
			}
			else if (key == "bgcolor") {	// color de fondo
				int r, g, b;
				levelIn >> r >> g >> b;
				bgcolor = { (Uint8)r, (Uint8)g ,(Uint8)b };
			}
			else if (key == "balpoints") {	// puntos por globo
				levelIn >> aux;
				balPoints = aux;
			}
			else if (key == "balspeed") {	// velocidad maxima del globo
				levelIn >> aux;
				balSpeed = aux;
			}
			else if (key == "goal") {		// meta de puntos
				levelIn >> aux;
				goal = aux;
				goalEndgame = aux != 0;
			}
			else if (key == "butterflies") {// mariposas
				levelIn >> aux;
				currentBtfly = aux;
				btflyEndgame = aux > 0;
			}
			else {	// descartar linea
				levelIn.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			}
		}
	}
	catch (const char* error) {
		std::cout << std::format("ERROR: {} Default settings won't be overriden.\n", error);
	}

	// se aplica el color de fondo independientemente de si ha sido cambiado
	SDL_SetRenderDrawColor(getGame()->getRenderer(), bgcolor.r, bgcolor.g, bgcolor.b, SDL_ALPHA_OPAQUE);

	// se crean los objetos iniciales del juego
	auto* bw = new Bow(this,
		Vector2D<float>(
			SDLApplication::WINDOW_WIDTH / 16,
			SDLApplication::WINDOW_HEIGHT / 2),
		7.0f);
	addObject(bw);
	_scObjs.push_back(bw);
	_eventHdr.push_back(bw);

	_gmObjs.push_back(new InfoBar(this));
	for (int i = 0; i < currentBtfly; i++) addRndButterfly();
}

bool PlayState::loadNextLevel() {
	if (std::filesystem::exists((std::string)LEVEL_ROOT + std::to_string(curLevel + 1) + ".txt")) {
		// carga del siguiente nivel
		curLevel++;
		loadFLevel(curLevel);
	}
	else {
		std::cout << "There's no levels left!\n";
		return true;
	}

	return false;
}

void PlayState::addScore(int base, int mult) {
	score += base * mult;
	std::cout << std::format("Current score: {}\n", score);
}

int PlayState::generateRndInt(int min, int max) {
	return std::uniform_int_distribution<int>(min, max)(rndGenerator);
}

void PlayState::saveFile(std::string dir) {
	std::ofstream savFile;
	savFile.open(dir);

	// atributos del game
	savFile << nArrows << " " << balPoints << " " << goal << " " << curLevel << " "
		<< balDelay << " " << bgcolor << " " << score << " " << totalScore << " "
		<< btflyEndgame << " " << goalEndgame << " " << balSpeed << " " << currentBtfly << "\n";

	for (auto* sav : _scObjs) {
		sav->save(savFile);
	}

	savFile.close();

	std::cout << "Partida guardada\n";
}

void PlayState::loadFile(std::string dir) {
	// borrado de los objetos del juego antes de cargar los nuevos
	clearObjects();

	// archivo
	std::ifstream savFile;
	savFile.open(dir);

	// atributos del game
	savFile >> nArrows >> balPoints >> goal >> curLevel >> balDelay >> bgcolor
		>> score >> totalScore >> btflyEndgame >> goalEndgame >> balSpeed >> currentBtfly;

	// objetos/atributos especiales
	_gmObjs.push_back(new InfoBar(this));
	SDL_SetRenderDrawColor(getGame()->getRenderer(), bgcolor.r, bgcolor.g, bgcolor.b, SDL_ALPHA_OPAQUE);
	mustDelBfr = 0;

	Bow* bowAux;
	char aux;
	SceneObject* auxObj;
	while (savFile >> aux) {
		switch (aux) {
		case 'B':	// Bow
			auxObj = bowAux = new Bow(this);
			_eventHdr.push_back(bowAux);
			break;
		case 'U':	// Butterfly
			auxObj = new Butterfly(this);
			break;
		case 'A':	// Arrow
			auxObj = new Arrow(this);
			break;
		case 'L':	// Balloon
			auxObj = new Balloon(this);
			break;
		case 'R':	// Reward
			auxObj = new Reward(this);
			break;
		default:
			auxObj = nullptr;
			std::cout << "Error en el cargado, cabecera no reconocida.";
		}

		if (auxObj != nullptr) {
			auxObj->load(savFile);
			addObject(auxObj);
		}
	}

	savFile.close();

	std::cout << "Partida cargada con exito\n";
}

void PlayState::addObject(SceneObject* obj) {
	// se añaden a sus respectivas listas
	_gmObjs.push_back(obj);
	_scObjs.push_back(obj);
    
	obj->setListIterator(std::prev(_scObjs.end()));
}

void PlayState::removeObject(SceneObject::SceneObjIteraror it) {
	_scObjs.erase(it);
}

void PlayState::clearObjects() {
	GameState::clearObjects();
	_scObjs.clear();
}

void PlayState::spawnReward(Vector2D<float> pos) {
	addObject(new Reward(this, pos));
}

void PlayState::quickSave() {
	saveFile(QUICK_SAVE_LOC);
}

void PlayState::quickLoad() {
	loadFile(QUICK_SAVE_LOC);
}
