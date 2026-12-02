#include "Window.h"
#include "config.h"
#include "raylib.h"

static void applyWindowFlags()
{
	unsigned int flags = 0;
	if (WINDOW_RESIZABLE)
	{
		flags |= FLAG_WINDOW_RESIZABLE;
	}
	if (WINDOW_FULLSCREEN)
	{
		flags |= FLAG_FULLSCREEN_MODE;
	}
	if (WINDOW_VSYNC)
	{
		flags |= FLAG_VSYNC_HINT;
	}
	if (WINDOW_MSAA)
	{
		flags |= FLAG_MSAA_4X_HINT;
	}
	if (WINDOW_UNDECORATED)
	{
		flags |= FLAG_WINDOW_UNDECORATED;
	}
	if (WINDOW_TOPMOST)
	{
		flags |= FLAG_WINDOW_TOPMOST;
	}
	SetConfigFlags(flags);
}

void Window::run()
{
	applyWindowFlags();
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
	// InitAudioDevice();
	SetTargetFPS(TARGET_FPS);
	SetExitKey(KEY_NULL);

	game = std::make_unique<Game>();

	while (!WindowShouldClose())
	{
		game->update();

		BeginDrawing();
		ClearBackground(RAYWHITE);
		game->draw();
		EndDrawing();
	}

	game.reset(); // unload the resources before closing the window
	// CloseAudioDevice();
	CloseWindow();
}
