#pragma once
#include "MobileObject.h"

constexpr int BALLOON_SIZE = 100;
constexpr int REWARD_CHANCE = 30;

class Balloon : public MobileObject
{
public:
	Balloon(GameState* gm);
	Balloon(GameState* gm, Vector2D<float> pos, float speed, int color = 0);

	void render() const override;
	bool update(float delta) override;

	void save(std::ostream& out) override;
	void load(std::istream& in) override;

	bool hit(const Rectangle& obj) override;

private:
	// variables
	int _color;

	// variables internas
	int _animationState = 0;
	bool _alive = true;
	int _timeSncLastFrame = 0;
};

