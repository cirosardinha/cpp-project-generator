#pragma once

#include "raylib.h"

struct ResourceManager
{
	// Texture2D playerTexture;
	// Sound jumpSound;
	// Music backgroundMusic;
	bool loaded = false;

	ResourceManager() = default;
	~ResourceManager();
	ResourceManager(const ResourceManager&) = delete;
	ResourceManager& operator=(const ResourceManager&) = delete;

	void load();
	void unload();
};
