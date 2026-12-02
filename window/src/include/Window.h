#pragma once

#include <memory>

#include "App.h"

class Window
{
public:
	void run();

private:
	std::unique_ptr<App> app;
};
