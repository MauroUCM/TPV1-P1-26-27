#pragma once
#include "GameObject.h"
#include "texture.h"
#include "rectangle.h"
#include "vector2D.h"

class Label : public GameObject
{
public:
	Label(GameState* gm, Texture* text, Vector2D<float> pos);
	
	void render() const override;
	virtual bool update(float delta) override;

protected:
	Rectangle _rec;

private:
	Texture* _text;

};
