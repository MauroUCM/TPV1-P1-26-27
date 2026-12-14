#include "SDLApplication.h"
#include <string>
#include <SDL3_image/SDL_image.h>
#include <fstream>
#include <filesystem>
#include "texture.h"

#include "PlayState.h"
#include "MainMenuState.h"
#include "PauseState.h"

using namespace std;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";

// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, SDLApplication::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	TextureSpec{"arrow.png"},
	TextureSpec{"balloons.png", 7 , 6},
	TextureSpec{"rewards.png", 10, 8},	
	TextureSpec{"butterfly.png", 4, 10},
	TextureSpec{"menuBackground.png"},
	TextureSpec{"texts/cargarPartida.png"},
	TextureSpec{"texts/continuar.png"},
	TextureSpec{"texts/guardarPartida.png"},
	TextureSpec{"texts/nivel.png"},
	TextureSpec{"texts/nuevaPartida.png"},
	TextureSpec{"texts/puntuacion.png"},
	TextureSpec{"texts/salir.png"},
	TextureSpec{"texts/volverAlMenu.png"},
};

SDLApplication::SDLApplication()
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

	pushState(new MainMenuState(this));
}

SDLApplication::~SDLApplication() {
	// Liberacion de la memoria reservada
	for (Texture* tex : textures) delete tex;

	// Liberacion de recursos de SDL
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void SDLApplication::render() const {
	SDL_RenderClear(renderer);

	GameStateMachine::render();

	SDL_RenderPresent(renderer);
}

void SDLApplication::update(const float delta) {
	GameStateMachine::update(delta);

	if (empty()) exit = true;

	lastUpdate = SDL_GetTicks();
}

void SDLApplication::run() {
	while (!exit) {
		float currentTime = SDL_GetTicks();

		handleEvents();
		update(currentTime - lastUpdate);
		render();
	}
}

void SDLApplication::handleEvents() {
	SDL_Event event;

	// Only quit is handled directly, everything else is delegated
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			exit = true;

		GameStateMachine::handleEvent(event);
	}
}

void SDLApplication::newGame() {
	replaceState(new PlayState(this, true));
}

void SDLApplication::loadGame() {
	while (!empty()) popState();
	pushState(new PlayState(this, false));
}

// Static cast peligroso, llamar solo cuando se sabe con certeza que el PlayState es el siguiente estado
void SDLApplication::saveGame(std::string dir) {
	popState();
	static_cast<PlayState&>(getState()).saveFile(dir);
}

void SDLApplication::exitGame() {
	exit = true;
}

void SDLApplication::pauseGame() {
	pushState(new PauseState(this));
}

void SDLApplication::backToMenu() {
	while (!empty()) popState();
	pushState(new MainMenuState(this));
}
