#pragma once
#include "GameState.h"
#include <SDL3/SDL.h>
#include <array>
#include <istream>
#include <vector>
#include <random>
#include <list>

#include "rectangle.h"
#include "SDLApplication.h"
#include "fileDialog.h"

// Declaraciones anticipadas
class Texture;
class SceneObject;

class PlayState : public GameState
{
public:
	// Numero por el que son mulitplicadas todas las velocidades
	static constexpr float SPEED_RATIO = 0.1f;
	// Velocidad de las flechas
	static constexpr float DEFAULT_ARROW_SPEED = 10.0f;
	// Velocidad por defecto de los balloons
	static constexpr float DEFAULT_BALLOON_SPEED = 0.2f;

	// struct para colores RGB
	struct RGBColor
	{
		int r, g, b;

		friend std::ostream& operator<<(std::ostream& out, const RGBColor& rgb) {
			return out << rgb.r << " " << rgb.g << " " << rgb.b;
		}
		friend std::istream& operator>>(std::istream& in, RGBColor& rgb) {
			in >> rgb.r >> rgb.g >> rgb.b;
			return in;
		}
	};

	PlayState(SDLApplication* gm, bool isNewGame);
	~PlayState();

	void update(float delta) override;
	void handleEvent(const SDL_Event& event) override;

	// spawnea un arrow
	void spawnArrow(const Vector2D<float>& pos);

	// añade num arrows a la reserva
	void addArrow(int num) { nArrows += num; }

	// devuelve el numero de flechas restantes
	const int& getArrows() const { return nArrows; };

	// añade base * mult a la puntuacion
	void addScore(int base, int mult);

	// resta uno al contador de butterflies
	void substractBtf() { currentBtfly--; };

	// devuelve el valor en puntos de los globos
	int getBalPoints() const { return balPoints; };

	// suma 'num' a unclosableObjs
	void addUnclosable(int num) { mustDelBfr += num; };

	// Comprueba si hay algún objeto colocado en ese rectángulo
	bool checkCollision(const Rectangle& rect);

	// Genera un int aleatorio
	int generateRndInt(int min, int max);

	// Elimina el iterador de la lista de objetos
	void removeObject(std::list<SceneObject*>::iterator it);

	// Spawn rewards
	void spawnReward(Vector2D<float> pos);

	// hace que el siguiente nivel sea cargado en el proximo update
	void ActivateNextLevel() { mustLoadNextLev = true; }

	// Save y load
	void saveFile(std::string dir);
	void loadFile(std::string dir);

private:
	void addObject(SceneObject* obj);
	void addRndBalloon();
	void addRndButterfly();

	void loadFLevel(int level);
	bool loadNextLevel();

	void quickSave();
	void quickLoad();

	bool exit;

	// Atributos del juego
	int nArrows = 7,
		balPoints = 1,
		goal = 10,
		curLevel = 0;
	float balDelay = 500,
		balSpeed = DEFAULT_BALLOON_SPEED;
	RGBColor bgcolor = { 44, 168, 94 };
	long score = 0,
		totalScore = 0;
	bool btflyEndgame = false,
		goalEndgame = true,
		mustLoadNextLev = false;

	// Variables internas
	std::mt19937_64 rndGenerator;
	float lastUpdate;
	float balElapsed;
	int mustDelBfr; // cuenta el numero de objetos que tienen que destruirse antes de terminar la partida
	int currentBtfly; // cuenta el numero de mariposas presentes, si llega a cero y la configuracion lo indica termina la partida 

	// Elementos del juego
	std::list<SceneObject*> _scObjs;
	FileDialog* _fileDlg;

protected:
	void clearObjects() override;
};

