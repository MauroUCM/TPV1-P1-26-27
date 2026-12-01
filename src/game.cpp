#include "game.h"
#include <string>
#include <SDL3_image/SDL_image.h>
#include <fstream>
#include <filesystem>
#include "texture.h"
#include "SceneObject.h"

//#include "Balloon.h"
//#include "Bow.h"
//#include "Arrow.h"
//#include "Butterfly.h"
//#include "InfoBar.h"

#include "PlayState.h"

using namespace std;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";
constexpr const char* SAVE_LOC = "../saved.txt";

// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	TextureSpec{"arrow.png"},
	TextureSpec{"balloons.png", 7 , 6},
	TextureSpec{"rewards.png", 10, 8},	
	TextureSpec{"butterfly.png", 4, 10},
};

Game::Game()
  : exit(false)
{
	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw "SDL_Init: "s + SDL_GetError();

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE,
	                                 WINDOW_WIDTH, WINDOW_HEIGHT,
	                                 0, &window, &renderer))
		throw "window or renderer: "s + SDL_GetError();

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
	}
	catch (...) {
		// libera la memoria reservada
		for (Texture* tex : textures) delete tex;
		throw; // relanza la excepción
	}

	// Configura que se pueden utilizar capas translúcidas
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	
	//// Inicializa variables internas
	//rndGenerator = std::mt19937_64(std::random_device()());
	//lastUpdate = SDL_GetTicks();
	//balElapsed = 0;
	//mustDelBfr = 0;

	//// lectura del archivo y carga el nivel
	//loadFLevel(1);

	pushState(new PlayState(this));
}

Game::~Game() {
	// Liberacion de la memoria reservada
	for (Texture* tex : textures) delete tex;
	//for (GameObject* go : _objs) delete go;

	// Liberacion de recursos de SDL
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void Game::render() const {
	SDL_RenderClear(renderer);

	GameStateMachine::render();

	//for (SceneObject* rend : _objs) rend->render();

	SDL_RenderPresent(renderer);
}

void Game::update(const float delta) {
	GameStateMachine::update(delta);

	if (empty()) exit = true;

	//for (auto updt = _objs.begin(); updt != _objs.end(); ) {
	//	if (!(*updt)->update(delta)) {
	//		delete* updt;
	//		updt = _objs.erase(updt);
	//	}
	//	else updt++;
	//}

	//// generación de globos
	//balElapsed += delta;
	//if (balElapsed >= balDelay) addRndBalloon();

	//// comprueba si es el final del juego
	//if (mustDelBfr <= 0) {
	//	if (nArrows <= 0 || (btflyEndgame && currentBtfly <= 0)) {
	//		exit = true;
	//	}
	//	else if (score >= goal && goalEndgame) {
	//		exit = loadNextLevel();
	//	}
	//}

	lastUpdate = SDL_GetTicks();
}

void Game::run() {
	while (!exit) {
		float currentTime = SDL_GetTicks();

		handleEvents();
		update(currentTime - lastUpdate);
		render();
	}

	//// bucle principal del juego
	//while (!exit) { 
	//	float currentTime = SDL_GetTicks();

	//	handleEvents();
	//	update(currentTime - lastUpdate);
	//	render();

	//	float elapsedRun = SDL_GetTicks() - currentTime;
	//	if (elapsedRun < FRAME_PERIOD) SDL_Delay(FRAME_PERIOD - elapsedRun);
	//}

	//std::cout << std::format("You got up to level {}!\n", curLevel);
	//std::cout << std::format("FINAL TOTAL SCORE: {}\n", totalScore + score);
}

void Game::handleEvents() {
	SDL_Event event;

	// Only quit is handled directly, everything else is delegated
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			exit = true;

		GameStateMachine::handleEvent(event);

		//if (event.type == SDL_EVENT_KEY_DOWN && event.key.mod & SDL_KMOD_CTRL) {
		//	switch (event.key.key)
		//	{
		//	case SDLK_O:
		//		loadGame();
		//		break;
		//	case SDLK_S:
		//		saveGame();
		//		break;
		//	}
		//}

		//bow->handleEvent(event);
	}
}

//bool Game::checkCollision(const Rectangle& rect){
//	for (auto* col : _objs) if (col->hit(rect)) return true;
//	return false;
//}
//
// void Game::addRndBalloon() {
//	_objs.push_back(new Balloon(
//		this,
//		Vector2D(
//			(float)uniform_int_distribution<int>(WINDOW_WIDTH / 3.0f, WINDOW_WIDTH - BOW_SIZE)(rndGenerator),
//			(float)WINDOW_HEIGHT),
//		-(float)uniform_int_distribution<int>(1, 5)(rndGenerator),
//		uniform_int_distribution<int>(0, 6)(rndGenerator)));
//
//	balElapsed = 0;
// }
//
// void Game::addRndButterfly() {
//	_objs.push_back(new Butterfly(
//		this,
//		Vector2D(
//			(float)uniform_int_distribution<int>(0, Game::WINDOW_WIDTH - BTF_SIZE)(rndGenerator),
//			(float)uniform_int_distribution<int>(0, Game::WINDOW_HEIGHT - BTF_SIZE)(rndGenerator))));
// }
//
// void Game::addArrow(const Vector2D<float>& pos) {
//	 nArrows--;
//	 _objs.push_back(new Arrow(this, pos, DEFAULT_ARROW_SPEED));
// }
//
// void Game::loadFLevel(int lev) {
//	 for (GameObject* go : _objs) delete go;
//	 _objs.clear();
//
//	 curLevel = lev;
//	 totalScore += score;
//	 score = 0;
//	 btflyEndgame = false;
//	 currentBtfly = 0;
//
//	// Lectura del archivo
//	try {
//		std::ifstream levelIn;
//		string fileName = (string)LEVEL_ROOT + std::to_string(lev) + ".txt",
//			key;
//		int aux;
//
//		levelIn.open(fileName);
//		if (!levelIn.is_open()) throw "Level file not found.";
//		while (levelIn >> key) {
//			if (key == "arrows") {			// numero de flechas
//				levelIn >> aux;
//				nArrows = aux;
//			}
//			else if (key == "baldelay") {	// tiempo entre globos
//				levelIn >> aux;
//				balDelay = aux;
//			}
//			else if (key == "bgcolor") {	// color de fondo
//				int r, g, b;
//				levelIn >> r >> g >> b;
//				bgcolor = { (Uint8)r, (Uint8)g ,(Uint8)b };
//			}
//			else if (key == "balpoints") {	// puntos por globo
//				levelIn >> aux;
//				balPoints = aux;
//			}
//			else if (key == "goal") {		// meta de puntos
//				levelIn >> aux;
//				goal = aux;
//				goalEndgame = aux != 0;
//			}
//			else if (key == "butterflies") {// mariposas
//				levelIn >> aux;
//				currentBtfly = aux;
//				btflyEndgame = aux > 0;
//			}
//			else {	// descartar linea
//				levelIn.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
//			}
//		}
//	}
//	catch (const char* error) {
//		std::cout << std::format("ERROR: {} Default settings won't be overriden.\n", error);
//	}
//
//	// se aplica el color de fondo independientemente de si ha sido cambiado
//	SDL_SetRenderDrawColor(renderer, bgcolor.r, bgcolor.g, bgcolor.b, SDL_ALPHA_OPAQUE);
//
//	// se crean los objetos iniciales del juego
//	bow = new Bow(this,
//		Vector2D<float>(
//			WINDOW_WIDTH / 16,
//			WINDOW_HEIGHT / 2),
//		7.0f);
//	_objs.push_back(bow);
//	_objs.push_back(new InfoBar(this));
//
//	for (int i = 0; i < currentBtfly; i++) addRndButterfly();
// }
//
// bool Game::loadNextLevel() {
//	if (std::filesystem::exists((string)LEVEL_ROOT + std::to_string(curLevel + 1) + ".txt")) {
//		// carga del siguiente nivel
//		curLevel++;
//		loadFLevel(curLevel);
//	}
//	else {
//		std::cout << "There's no levels left!\n";
//		return true;
//	}
//
//	return false;
// }
//
// void Game::addScore(int base, int mult) {
//	 score += base * mult;
//	 std::cout << std::format("Current score: {}\n", score);
// }
//
// int Game::generateRndInt(int min, int max) {
//	 return uniform_int_distribution<int>(min, max)(rndGenerator);
// }
//
// void Game::saveGame() {
//	 std::ofstream savFile;
//	 savFile.open(SAVE_LOC);
//
//	 // atributos del game
//	 savFile << nArrows << " " << balPoints << " " << goal << " " << curLevel << " "
//		 << balDelay << " " << bgcolor << " " << score << " " << totalScore << " "
//		 << btflyEndgame << " " << goalEndgame << "\n";
//
//	 for (GameObject* sav : _objs) {
//		 sav->save(savFile);
//	 }
//
//	 savFile.close();
//
//	 std::cout << "Partida guardada\n";
// }
//
// void Game::loadGame() {
//	 // borrado de los objetos del juego antes de cargar los nuevos
//	 for (GameObject* go : _objs) delete go;
//	 _objs.clear();
//
//	 // archivo
//	 std::ifstream savFile;
//	 savFile.open(SAVE_LOC);
//
//	 // atributos del game
//	 savFile >> nArrows >> balPoints >> goal >> curLevel >> balDelay >> bgcolor 
//		 >> score >> totalScore >> btflyEndgame >> goalEndgame;
//
//	 // objetos/atributos especiales
//	 _objs.push_back(new InfoBar(this));
//	 SDL_SetRenderDrawColor(renderer, bgcolor.r, bgcolor.g, bgcolor.b, SDL_ALPHA_OPAQUE);
//
//	 char aux;
//	 SceneObject* auxObj;
//	 while (savFile  >> aux) {
//		 switch (aux) {
//		 case 'B':	// Bow
//			 bow = new Bow(this);
//			 auxObj = bow;
//			 break;
//		 case 'U':	// Butterfly
//			 auxObj = new Butterfly(this);
//			 break;
//		 case 'A':	// Arrow
//			 auxObj = new Arrow(this);
//			 break;
//		 case 'L':	// Balloon
//			 auxObj = new Balloon(this);
//			 break;
//		 default:
//			 auxObj = nullptr;
//			 cout << "Error en el cargado, cabecera no reconocida.";
//		 }
//
//		 if (auxObj != nullptr) {
//			 auxObj->load(savFile);
//			 _objs.push_back(auxObj);
//		 }
//	 }
//
//	 savFile.close();
//
//	 std::cout << "Partida cargada con exito\n";
// }
