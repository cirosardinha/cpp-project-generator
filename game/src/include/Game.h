#pragma once

#include "ResourceManager.h"

enum GameState
{
	STATE_MENU,
	STATE_GAMEPLAY,
	STATE_GAMEOVER,
	STATE_COUNT
};

class Game
{
public:
	ResourceManager resourceManager;
	float deltaTime;

	Game();

	void update();
	void draw();
	void changeState(GameState newState);

private:
	GameState currentState;
};
