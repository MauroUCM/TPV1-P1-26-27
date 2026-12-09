#pragma once
#include "GameObject.h"
#include "SDLApplication.h"
#include "PlayState.h"

constexpr float ICON_SIZE = 10.0f;

class InfoBar : public GameObject
{
public:
	InfoBar(GameState* gm);
	~InfoBar();

	void render() const override;
	bool update(float delta) override { return true; };

	// vacios porque depende del game para funcionar
	virtual void save(std::ostream& out) override {};
	virtual void load(std::istream& in) override {};

private:
	const Vector2D<float> _sepDist = { ICON_SIZE * 2, 0.0f };
	Rectangle* _rec;
	Texture* _text;

	PlayState* getState() const { return static_cast<PlayState*>(_gameState); };
};

