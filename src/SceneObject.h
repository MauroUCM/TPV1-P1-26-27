#pragma once
#include"GameObject.h"
#include "texture.h"
#include "rectangle.h"
#include "PlayState.h"

class SceneObject : public GameObject
{
public:
	using SceneObjIteraror = std::list<SceneObject*>::iterator;

	SceneObject(GameState* gm, Texture* text);
	SceneObject(GameState* gm, Texture* text, Rectangle* rec);
	~SceneObject();

	void setListIterator(SceneObjIteraror it) { listIt = it; }
	SceneObjIteraror getListIterator() { return listIt; }

	void save(std::ostream& out) override;
	void load(std::istream& in) override;

	// de normal devuelve false, cada objeto debe reconfigurarlo en su clase
	virtual bool hit(const Rectangle&) { return false; };

protected:
	Rectangle* _rec;
	Texture* _text;
	SceneObjIteraror listIt;

	PlayState* getState() const { return static_cast<PlayState*>(_gameState); };
};
