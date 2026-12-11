#include "Balloon.h"

Balloon::Balloon(GameState* gm) : MobileObject(gm, gm->getGame()->getTexture(SDLApplication::BALLOONS)) {}

Balloon::Balloon(GameState* gm, Vector2D<float> pos, float speed, int color)
	: MobileObject(gm, gm->getGame()->getTexture(SDLApplication::BALLOONS), Rectangle(pos, BALLOON_SIZE),
		Vector2D(0.0f, 1.0f)* (speed * PlayState::SPEED_RATIO)), _color(color) {

}

void Balloon::render() const {
	if (_text != nullptr) {
		_text->renderFrame(_rec.to_sdl(), _color, _animationState);
	}
}

bool Balloon::update(float delta) {
	MobileObject::update(delta);
	_timeSncLastFrame += delta;

	// se elimina si sale de la pantalla
	if (_rec.getTopLeftCorner().getY() < -BALLOON_SIZE) _alive = false;

	// animacion (la de morir mas que nada)
	if (!_alive && _timeSncLastFrame >= SDLApplication::ANIM_FRAMES_RATE) {
		_animationState++;
		_timeSncLastFrame = 0;
	}

	if (_animationState >= _text->getNumColumns()) {
		getState()->removeObject(listIt);
		return false;
	}
	else return true;
}

// verifica si hay impacto
bool Balloon::hit(const Rectangle& obj) {
	if (_rec.hasIntersection(obj) && _alive) {
		_alive = false;
		if(getState()->generateRndInt(0, 100) < REWARD_CHANCE)
			getState()->spawnReward(_rec.getTopLeftCorner());
		return true;
	}
	else return false;
}


void Balloon::save(std::ostream& out) {
	out << "L ";
	MobileObject::save(out);
	out << _color << " " << _alive << "\n";
}

void Balloon::load(std::istream& in) {
	MobileObject::load(in);
	in >> _color >> _alive;
}
