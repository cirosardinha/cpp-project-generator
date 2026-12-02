#pragma once

#include <functional>

namespace ui
{

// after InitWindow; dp units scale with the window height / baseHeight
void init(int baseHeight);
// before CloseWindow
void shutdown();

bool load(const char* name, const char* path);
void show(const char* name);
void hide(const char* name);

void onClick(const char* name, const char* elementId, std::function<void()> callback);

void update();
// between BeginDrawing and EndDrawing
void render();

} // namespace ui
