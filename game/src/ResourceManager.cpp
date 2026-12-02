#include "ResourceManager.h"

void ResourceManager::load()
{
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

	loaded = false;
}

ResourceManager::~ResourceManager()
{
	unload();
}
