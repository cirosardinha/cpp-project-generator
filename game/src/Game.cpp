#include <array>
#include <cstddef>

#include "Game.h"
#include "Input.h"
#include "States.h"
#include "config.h"
#include "raylib.h"

struct StateFunctions
{
	void (*update)(Game& game);
	void (*draw)(Game& game);
};

// in the same order as the GameState enum
static const std::array stateTable = {
	StateFunctions{updateMenu, drawMenu},
	StateFunctions{updateGameplay, drawGameplay},
	StateFunctions{updateGameOver, drawGameOver},
};
static_assert(stateTable.size() == static_cast<size_t>(STATE_COUNT), "stateTable needs one row per state");

Game::Game() :
	deltaTime(0.0f),
	currentState(STATE_MENU)
{
	resourceManager.load();
}

void Game::update()
{
	handleInput(*this);
	deltaTime = GetFrameTime();
	if (deltaTime > MAX_DELTA_TIME)
	{
		deltaTime = MAX_DELTA_TIME;
	}
	stateTable[currentState].update(*this);
}

void Game::draw()
{
	stateTable[currentState].draw(*this);
}

void Game::changeState(GameState newState)
{
	currentState = newState;
}
