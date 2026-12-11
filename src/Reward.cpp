#include "Reward.h"

Reward::Reward(GameState* gm) : MobileObject(gm, gm->getGame()->getTexture(SDLApplication::REWARDS)) {}

Reward::Reward(GameState* gm, Vector2D<float> pos, int typ)
	: MobileObject(gm, gm->getGame()->getTexture(SDLApplication::REWARDS)), _type(typ) {
	_rec = Rectangle(pos, REWARD_SIZE * 2, REWARD_SIZE);
	_vel = { 0.0f, REWARD_DEFAULT_SPEED * PlayState::SPEED_RATIO };

	if (_type == RANDOM)
		_type = getState()->generateRndInt(1, RANDOM) - 1;
}

void Reward::render() const {
	_text->renderFrame(_rec.to_sdl(), _type, _animationState);
}

bool Reward::update(float delta) {
	MobileObject::update(delta);
	_timeSncLastFrame += delta;

	// cosas de la animacion
	if (_timeSncLastFrame >= SDLApplication::ANIM_FRAMES_RATE) {
		if (_animationState >= _text->getNumColumns()) _animationState = 0;
		else _animationState++;
		_timeSncLastFrame = 0;
	}

	// se elimina si sale de la pantalla
	if (_rec.getTopLeftCorner().getY() >= SDLApplication::WINDOW_HEIGHT) {
		_alive = false;
	} 
	
	if(!_alive) getState()->removeObject(listIt);

	return _alive;
}

void Reward::save(std::ostream& out) {
	out << "R ";
	MobileObject::save(out);
	out << _type << "\n";
}

void Reward::load(std::istream& in) {
	MobileObject::load(in);
	in >> _type;
}

bool Reward::hit(const Rectangle& obj) {
	if (_rec.hasIntersection(obj) && _alive) {
		_alive = false;

		switch (_type)
		{
		case LEVEL_UP:
			getState()->ActivateNextLevel();
			break;
		case EXTRA_ARROWS:
			getState()->addArrow(NUM_ARROWS_RELOAD);
			break;
		}
	}
	
	return false;
}
