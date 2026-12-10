#include "Button.h"
#include <SDL3/SDL_mouse.h>

Button::Button(GameState* gm, Texture* text, Vector2D<float> pos) : Label(gm, text, pos) {
	isMouseHovering = false;
}

void Button::render() const {
	if (isMouseHovering) _text->render(_rec.to_sdl(), DEFAULT_HOVER_COLOR);
	else Label::render();
}

bool Button::update(float delta) {
	SDL_FPoint po;
	SDL_FRect auxRec = _rec.to_sdl();
	SDL_GetMouseState(&po.x, &po.y);
	isMouseHovering = SDL_PointInRectFloat(&po, &auxRec);

	return true;
}

void Button::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event.button.button == SDL_BUTTON_LEFT) {
		SDL_FPoint point{ event.button.x, event.button.y };

		SDL_FRect auxRec = _rec.to_sdl();
		if (SDL_PointInRectFloat(&point, &auxRec))
			_callbck();
	}
}
