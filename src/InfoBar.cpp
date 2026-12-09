#include "InfoBar.h"
#include "texture.h"

InfoBar::InfoBar(GameState* gm) : GameObject(gm) {
	_text = gm->getGame()->getTexture(SDLApplication::ARROW);
	_rec = new Rectangle(Vector2D(0.0f, ICON_SIZE * 2), ICON_SIZE * 5, ICON_SIZE);
}

InfoBar::~InfoBar() {
	delete _rec;
}

void InfoBar::render() const {
	if (_text != nullptr) {
		int arrows = getState()->getArrows();

		// el renderizado se repite cuantas veces flechas haya en game 
		for (int i = 0; i < arrows; i++) {
			_text->render(_rec->moved(_sepDist * (float)i).to_sdl(), -90);
		}
	}
}

