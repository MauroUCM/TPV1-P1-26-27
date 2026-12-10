#include "Label.h"

Label::Label(GameState* gm, Texture* text, Vector2D<float> pos) : GameObject(gm), _text(text) {
	_rec = Rectangle(pos, text->getFrameWidth(), text->getFrameHeight());
	_rec.move({ -_rec.getWidth() / 2, -_rec.getHeight() / 2 });
}

void Label::render() const {
	if (_text != nullptr) {
		_text->render(_rec.to_sdl());
	}
}

bool Label::update(float delta) {
	return true; 
}
