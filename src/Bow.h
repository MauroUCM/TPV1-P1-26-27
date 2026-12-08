#pragma once
#include "MobileObject.h"
#include "EventHandler.h"

constexpr int BOW_SIZE = 100;

class Bow : public MobileObject, public EventHandler
{
public:
	Bow(GameState* gm);
	Bow(GameState* gm, Vector2D<float> pos, float speed);

	void render() const override;
	bool update(float delta) override;
	void handleEvent(const SDL_Event& event) override;

	virtual void save(std::ostream& out) override;
	virtual void load(std::istream& in) override;

private:
	void shoot();

	float _speed;
	bool _armed;
};

