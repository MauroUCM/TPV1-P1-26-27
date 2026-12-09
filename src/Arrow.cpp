#include "Arrow.h"

Arrow::Arrow(GameState* gm) : MobileObject(gm, gm->getGame()->getTexture(SDLApplication::ARROW)) {
	SceneObject::getState()->addUnclosable(1);
}

Arrow::Arrow(GameState* gm, Vector2D<float> pos, float speed)
: MobileObject(gm, gm->getGame()->getTexture(SDLApplication::ARROW), new Rectangle(pos, ARROW_SIZE * 5, ARROW_SIZE), 
	Vector2D(speed * PlayState::SPEED_RATIO, 0.0f)) {
	_colRec = Rectangle(pos + Vector2D((float)ARROW_SIZE * 4, 0.0f), ARROW_SIZE / 5, ARROW_SIZE / 3);
	SceneObject::getState()->addUnclosable(1);
}

Arrow::~Arrow() {
	SceneObject::getState()->addUnclosable(-1);
}

void Arrow::render() const {
	if (_text != nullptr) {
		_text->renderFrame(_rec->to_sdl(), 0, 0);
	}
}

bool Arrow::update(float delta) {
	MobileObject::update(delta);

	_colRec.move(_vel * delta);
	if (SceneObject::getState()->checkCollision(_colRec)) {
		SceneObject::getState()->addScore(SceneObject::getState()->getBalPoints(), scoreMult);
		scoreMult++;
	}

	// comprobacion de si sale de la escenea
	if (_rec->getTopLeftCorner().getX() > SDLApplication::WINDOW_WIDTH) 
	{
		getState()->removeObject(listIt);
		return false;
	} 
	else return true;
}

void Arrow::save(std::ostream& out) {
	out << "A ";
	MobileObject::save(out);
	out << scoreMult << "\n";
}

void Arrow::load(std::istream& in) {
	MobileObject::load(in);
	in >> scoreMult;
	_colRec = Rectangle(_rec->getTopLeftCorner() + Vector2D((float)ARROW_SIZE * 4, 0.0f), ARROW_SIZE / 5, ARROW_SIZE / 3);
}
