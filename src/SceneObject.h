#pragma once
#include"GameObject.h"
#include "texture.h"
#include "rectangle.h"
#include "PlayState.h"

class SceneObject : public GameObject
{
public:
	SceneObject(GameState* gm, Texture* text);
	SceneObject(GameState* gm, Texture* text, Rectangle* rec);
	~SceneObject();

	virtual void render() const override = 0;
	virtual bool update(float delta) override = 0;

	virtual void save(std::ostream& out) override;
	virtual void load(std::istream& in) override;

	// de normal devuelve false, cada objeto debe configurarlo en su clase
	virtual bool hit(const Rectangle&);

protected:
	Rectangle* _rec;
	Texture* _text;

	PlayState* getState() const { return static_cast<PlayState*>(_gm); };
};
