#pragma once
#include "GameObject.h"
#include "texture.h"
#include "rectangle.h"
#include "vector2D.h"

class Label : public GameObject
{
public:
	Label(GameState* gm, Vector2D<float> pos);
	~Label();
	
	void render() const override;
	virtual bool update(float delta) override {};

private:
	Texture* _text;
	Rectangle* _rec;

};
