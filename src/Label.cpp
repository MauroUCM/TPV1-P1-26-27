#include "Label.h"

Label::Label(GameState* gm, Vector2D<float> pos) : GameObject(gm) {

}

Label::~Label() {
	delete _rec;
}

void Label::render() const {
	if (_text != nullptr) {
		_text->render(_rec->to_sdl());
	}
}
