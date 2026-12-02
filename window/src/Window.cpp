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
	SetTargetFPS(TARGET_FPS);

	app = std::make_unique<App>();

	while (!WindowShouldClose())
	{
		float deltaTime = GetFrameTime();
		if (deltaTime > MAX_DELTA_TIME)
		{
			deltaTime = MAX_DELTA_TIME;
		}

		app->update(deltaTime);

		BeginDrawing();
		ClearBackground(RAYWHITE);
		app->draw();
		EndDrawing();
	}

	app.reset(); // destroy the app before closing the window
	CloseWindow();
}
