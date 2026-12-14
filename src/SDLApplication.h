#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>
#include <istream>
#include <format>
#include "rectangle.h"
#include "gameStateMachine.h"

// Declaraciones anticipadas
class Texture;

/**
 * Clase principal del juego.
 */
class SDLApplication : private GameStateMachine
{
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Periodo entre frames de animacion en milisegundos
	static constexpr int ANIM_FRAMES_RATE = FRAME_PERIOD * 2;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;

	enum TextureName
	{
		BOW = 0,
		ARROW,
		BALLOONS,
		REWARDS,
		BUTTERFLY,
		BACKGROUND,
		LBLOAD,
		LBCONTINUE,
		LBSAVE,
		LBLEVEL,
		LBNEW_GAME,
		LBSCORE,
		LBEXIT,
		LBBACK_MENU,
		NUM_TEXTURES,
	};

	using GameStateMachine::pushState;
	using GameStateMachine::popState;
	using GameStateMachine::replaceState;

private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::array<Texture*, NUM_TEXTURES> textures;

	void render() const;
	void update(const float delta);
	void handleEvents();

	bool exit;
	float lastUpdate;

public:
	SDLApplication();
	~SDLApplication();

	// Obtiene un puntero a la ventana
	SDL_Window* getWindow() { return window; }
	// Obtiene un punter al renderer
	SDL_Renderer* getRenderer() { return renderer; }
	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;
	// Ejecuta el bucle principal
	void run();

	void newGame();
	void loadGame();
	void saveGame(std::string dir);
	void pauseGame();
	void exitGame();
	void backToMenu();
};

inline Texture*
SDLApplication::getTexture(TextureName name) const
{
	return textures[name];
}

#endif // GAME_H
