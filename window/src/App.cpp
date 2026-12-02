#include "App.h"
#include "raylib.h"

void App::update(float deltaTime) {}

void App::draw()
{
	const char* text = "Hello, raylib!";
	DrawText(text, (GetScreenWidth() - MeasureText(text, 40)) / 2, GetScreenHeight() / 2 - 20, 40, DARKGRAY);
}
