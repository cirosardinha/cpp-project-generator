#include "App.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

App::App()
{
	rlImGuiSetup(true);
}

App::~App()
{
	rlImGuiShutdown();
}

void App::update(float deltaTime) {}

void App::draw()
{
	const char* text = "Hello, raylib!";
	DrawText(text, (GetScreenWidth() - MeasureText(text, 40)) / 2, GetScreenHeight() / 2 - 20, 40, DARKGRAY);

	rlImGuiBegin();
	ImGui::Begin("Panel");
	ImGui::Text("FPS: %d", GetFPS());
	ImGui::End();
	rlImGuiEnd();
}
