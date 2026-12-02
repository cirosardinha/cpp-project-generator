#include "States.h"
#include "raylib.h"

void updateMenu(Game& game)
{
	if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		game.changeState(STATE_GAMEPLAY);
	}
}

void drawMenu(Game& game)
{
	const char* text = "Menu - press to continue";
	DrawText(text, (GetScreenWidth() - MeasureText(text, 20)) / 2, GetScreenHeight() / 2 - 10, 20, DARKGRAY);
}
