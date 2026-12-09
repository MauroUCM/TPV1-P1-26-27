#pragma once
#include "SceneObject.h"

class MobileObject : public SceneObject
{
public:
	MobileObject(GameState* gm, Texture* text);
	MobileObject(GameState* gm, Texture* text, Rectangle* rec, Vector2D<float> vel = { 0.0f, 0.0f });

	bool update(float delta) override;

	void save(std::ostream& out) override;
	void load(std::istream& in) override;

protected:
	Vector2D<float> _vel;
};
