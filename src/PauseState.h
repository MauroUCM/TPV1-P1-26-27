#pragma once
#include "GameState.h"
#include "texture.h"
#include "fileDialog.h"

class PauseState : public GameState
{
public:
	PauseState(SDLApplication* gm);
	~PauseState();

	void render() const override;
	void update(float delta) override;

private:
	void resumeGame();

	FileDialog* _fileDlg;

};

