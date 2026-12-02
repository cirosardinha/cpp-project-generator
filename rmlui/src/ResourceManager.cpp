#include "ResourceManager.h"
#include "Ui.h"
#include "config.h"

void ResourceManager::load()
{
	ui::init(WINDOW_HEIGHT);
	// playerTexture = LoadTexture("resources/images/player.png");
	// jumpSound = LoadSound("resources/sfx/jump.wav");
	// backgroundMusic = LoadMusicStream("resources/musics/theme.ogg");
	loaded = true;
}

void ResourceManager::unload()
{
	if (!loaded)
	{
		return;
	}

	// UnloadTexture(playerTexture);
	// UnloadSound(jumpSound);
	// UnloadMusicStream(backgroundMusic);
	ui::shutdown();

	loaded = false;
}

ResourceManager::~ResourceManager()
{
	unload();
}
