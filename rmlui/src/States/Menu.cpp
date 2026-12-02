#include "States.h"
#include "Ui.h"
#include "raylib.h"

static bool menuTried = false;
static bool menuLoaded = false;
static bool menuVisible = false;

static void startGame(Game& game)
{
	ui::hide("menu");
	menuVisible = false;
	game.changeState(STATE_GAMEPLAY);
}

void updateMenu(Game& game)
{
	if (!menuTried)
	{
		menuTried = true;
		menuLoaded = ui::load("menu", "resources/ui/menu.rml");
		if (menuLoaded)
		{
			ui::onClick("menu", "play", [&game] { startGame(game); });
		}
	}

	if (IsKeyPressed(KEY_ENTER))
	{
		startGame(game);
		return;
	}

	if (!menuLoaded)
	{
		return;
	}
	if (!menuVisible)
	{
		ui::show("menu");
		menuVisible = true;
	}
	ui::update();
}

void drawMenu(Game& game)
{
	if (menuLoaded)
	{
		ui::render();
		return;
	}
	const char* text = "Menu - press ENTER to continue";
	DrawText(text, (GetScreenWidth() - MeasureText(text, 20)) / 2, GetScreenHeight() / 2 - 10, 20, DARKGRAY);
}
