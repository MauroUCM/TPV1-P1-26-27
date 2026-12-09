#pragma once
#include <iostream>
#include "GameState.h"

class GameObject
{
public: 
	virtual ~GameObject() {};

	virtual void render() const = 0;
	virtual bool update(float delta) = 0;

protected:
	GameObject(GameState* gm) : _gameState(gm) {};

	GameState* _gameState;
};
