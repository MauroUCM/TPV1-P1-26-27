#include "Label.h"

Label::Label(GameState* gm, Vector2D<float> pos) : GameObject(gm) {

}

void Label::render() const {
	if (_text != nullptr) {
		_text->render(_rec.to_sdl());
	}
}
