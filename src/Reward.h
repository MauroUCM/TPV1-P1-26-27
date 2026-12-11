#pragma once
#include "MobileObject.h"

const float REWARD_SIZE = 20;
const float REWARD_DEFAULT_SPEED = 2.0f;
const int NUM_ARROWS_RELOAD = 3;

class Reward : public MobileObject
{
public:
	enum Type {
		LEVEL_UP = 0,
		EXTRA_ARROWS,
		RANDOM
	};

	Reward(GameState* gm);
	Reward(GameState* gm, Vector2D<float> pos, int typ = RANDOM);

	void render() const override;
	bool update(float delta) override;

	void save(std::ostream& out) override;
	void load(std::istream& in) override;

	bool hit(const Rectangle& obj) override;

private:
	// atributos
	int _type;

	// variables internas
	int _animationState = 0;
	int _timeSncLastFrame = 0;
	bool _alive = true;
};

