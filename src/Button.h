#pragma once
#include <functional>
#include "Label.h"
#include "EventHandler.h"

class Button : public Label, public EventHandler
{
public:
	using Callback = std::function<void()>;

	Button(GameState* gm, Texture* text, Vector2D<float> pos);

	void render() const override;
	bool update(float delta) override;
	void handleEvent(const SDL_Event& event) override;

	
	void connect(Callback cb) { _callbck = cb; };
	
private:
	Callback _callbck;

};
