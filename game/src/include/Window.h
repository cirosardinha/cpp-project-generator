#pragma once

#include <memory>

#include "Game.h"

class Window
{
public:
	void run();

private:
	std::unique_ptr<Game> game;
};
