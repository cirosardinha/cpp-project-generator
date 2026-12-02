#include "States.h"
#include "raylib.h"

void updateGameOver(Game& game)
{
	if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		game.changeState(STATE_MENU);
	}
}

void drawGameOver(Game& game)
{
	const char* text = "Game Over - press to return to the menu";
	DrawText(text, (GetScreenWidth() - MeasureText(text, 20)) / 2, GetScreenHeight() / 2 - 10, 20, DARKGRAY);
}
