#include "Button.h"

Button::Button(GameState* gm, Texture* text, Vector2D<float> pos) : Label(gm, text, pos) {

}

void Button::render() const {
	Label::render();
}

bool Button::update(float delta) {
	return Label::update(delta);
	
}

void Button::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event.button.button == SDL_BUTTON_LEFT) {
		SDL_FPoint point{ event.button.x, event.button.y };

		SDL_FRect aux = _rec.to_sdl();
		if (SDL_PointInRectFloat(&point, &aux))
			_callbck();
	}
}
