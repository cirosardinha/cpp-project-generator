#include "States.h"
#include "raylib.h"

void updateGameplay(Game& game)
{
	if (IsKeyPressed(KEY_ESCAPE))
	{
		game.changeState(STATE_GAMEOVER);
	}
}

void drawGameplay(Game& game)
{
	const char* text = "Gameplay - press ESC to end";
	DrawText(text, (GetScreenWidth() - MeasureText(text, 20)) / 2, GetScreenHeight() / 2 - 10, 20, DARKGRAY);
}
