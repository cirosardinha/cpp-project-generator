#include "Ui.h"

#include <RmlUi/Core.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "raylib.h"
#include "rlgl.h"

namespace
{

struct Geometry
{
	std::vector<Rml::Vertex> vertices;
	std::vector<int> indices;
};

class Renderer : public Rml::RenderInterface
{
public:
	Rml::CompiledGeometryHandle CompileGeometry(
		Rml::Span<const Rml::Vertex> vertices, Rml::Span<const int> indices
	) override
	{
		auto* geometry = new Geometry;
		geometry->vertices.assign(vertices.data(), vertices.data() + vertices.size());
		geometry->indices.assign(indices.data(), indices.data() + indices.size());
		return reinterpret_cast<Rml::CompiledGeometryHandle>(geometry);
	}

	void RenderGeometry(
		Rml::CompiledGeometryHandle handle, Rml::Vector2f translation, Rml::TextureHandle texture
	) override
	{
		const auto* geometry = reinterpret_cast<const Geometry*>(handle);
		const unsigned int textureId = texture != 0 ? static_cast<unsigned int>(texture) : rlGetTextureIdDefault();

		rlBegin(RL_TRIANGLES);
		rlSetTexture(textureId);
		for (const int index : geometry->indices)
		{
			const Rml::Vertex& v = geometry->vertices[static_cast<size_t>(index)];
			rlColor4ub(v.colour.red, v.colour.green, v.colour.blue, v.colour.alpha);
			rlTexCoord2f(v.tex_coord.x, v.tex_coord.y);
			rlVertex2f(v.position.x + translation.x, v.position.y + translation.y);
		}
		rlEnd();
		rlSetTexture(0);
	}

	void ReleaseGeometry(Rml::CompiledGeometryHandle handle) override { delete reinterpret_cast<Geometry*>(handle); }

	Rml::TextureHandle LoadTexture(Rml::Vector2i& dimensions, const Rml::String& source) override
	{
		Image image = LoadImage(source.c_str());
		if (image.data == nullptr)
		{
			return 0;
		}
		ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageAlphaPremultiply(&image);
		dimensions.x = image.width;
		dimensions.y = image.height;
		const Rml::TextureHandle handle = createTexture(image.data, image.width, image.height);
		UnloadImage(image);
		return handle;
	}

	Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> source, Rml::Vector2i dimensions) override
	{
		return createTexture(source.data(), dimensions.x, dimensions.y);
	}

	void ReleaseTexture(Rml::TextureHandle texture) override { rlUnloadTexture(static_cast<unsigned int>(texture)); }

	void EnableScissorRegion(bool enable) override
	{
		if (!enable)
		{
			EndScissorMode();
		}
	}

	void SetScissorRegion(Rml::Rectanglei region) override
	{
		BeginScissorMode(region.Left(), region.Bottom() - region.Height(), region.Width(), region.Height());
	}

private:
	static Rml::TextureHandle createTexture(const void* pixels, int width, int height)
	{
		const unsigned int id = rlLoadTexture(pixels, width, height, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
		if (id == 0)
		{
			return 0;
		}
		rlTextureParameters(id, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_LINEAR);
		rlTextureParameters(id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_LINEAR);
		return static_cast<Rml::TextureHandle>(id);
	}
};

// reads through raylib so it also works inside the Android APK
class Files : public Rml::FileInterface
{
public:
	Rml::FileHandle Open(const Rml::String& path) override
	{
		int size = 0;
		unsigned char* data = LoadFileData(path.c_str(), &size);
		if (data == nullptr)
		{
			return 0;
		}
		return reinterpret_cast<Rml::FileHandle>(new OpenFile{data, static_cast<size_t>(size), 0});
	}

	void Close(Rml::FileHandle file) override
	{
		auto* f = reinterpret_cast<OpenFile*>(file);
		UnloadFileData(f->data);
		delete f;
	}

	size_t Read(void* buffer, size_t size, Rml::FileHandle file) override
	{
		auto* f = reinterpret_cast<OpenFile*>(file);
		const size_t count = std::min(size, f->size - f->position);
		std::memcpy(buffer, f->data + f->position, count);
		f->position += count;
		return count;
	}

	bool Seek(Rml::FileHandle file, long offset, int origin) override
	{
		auto* f = reinterpret_cast<OpenFile*>(file);
		long base = 0;
		if (origin == SEEK_CUR)
		{
			base = static_cast<long>(f->position);
		}
		if (origin == SEEK_END)
		{
			base = static_cast<long>(f->size);
		}
		const long target = base + offset;
		if (target < 0 || static_cast<size_t>(target) > f->size)
		{
			return false;
		}
		f->position = static_cast<size_t>(target);
		return true;
	}

	size_t Tell(Rml::FileHandle file) override { return reinterpret_cast<OpenFile*>(file)->position; }

	size_t Length(Rml::FileHandle file) override { return reinterpret_cast<OpenFile*>(file)->size; }

private:
	struct OpenFile
	{
		unsigned char* data;
		size_t size;
		size_t position;
	};
};

class System : public Rml::SystemInterface
{
public:
	double GetElapsedTime() override { return GetTime(); }
};

class CallbackListener : public Rml::EventListener
{
public:
	explicit CallbackListener(std::function<void()> callback) :
		callback(std::move(callback))
	{
	}

	void ProcessEvent(Rml::Event& /*event*/) override { callback(); }

private:
	std::function<void()> callback;
};

struct State
{
	Renderer renderer;
	System system;
	Files files;
	Rml::Context* context = nullptr;
	std::map<std::string, Rml::ElementDocument*> documents;
	std::vector<std::unique_ptr<CallbackListener>> listeners;
	int width = 0;
	int height = 0;
	int baseHeight = 0;
};

std::unique_ptr<State> state;

Rml::ElementDocument* findDocument(const char* name)
{
	if (!state)
	{
		return nullptr;
	}
	const auto it = state->documents.find(name);
	return it == state->documents.end() ? nullptr : it->second;
}

// dp units scale with the window height, relative to the base height
void applyScale(Rml::Context* context, int height, int baseHeight)
{
	context->SetDensityIndependentPixelRatio(std::max(1.0f, height / static_cast<float>(baseHeight)));
}

void loadFont(const char* path)
{
	if (!Rml::LoadFontFace(path))
	{
		TraceLog(LOG_WARNING, "RmlUi: could not load the font %s", path);
	}
}

} // namespace

namespace ui
{

void init(int baseHeight)
{
	if (state)
	{
		return;
	}
	state = std::make_unique<State>();

	Rml::SetRenderInterface(&state->renderer);
	Rml::SetSystemInterface(&state->system);
	Rml::SetFileInterface(&state->files);
	if (!Rml::Initialise())
	{
		TraceLog(LOG_ERROR, "RmlUi: initialisation failed");
		state.reset();
		return;
	}

	state->width = GetScreenWidth();
	state->height = GetScreenHeight();
	state->context = Rml::CreateContext("main", Rml::Vector2i(state->width, state->height));

	state->baseHeight = baseHeight;
	applyScale(state->context, state->height, state->baseHeight);

	loadFont("resources/fonts/Rajdhani-Regular.ttf");
	loadFont("resources/fonts/Rajdhani-Bold.ttf");
}

void shutdown()
{
	if (!state)
	{
		return;
	}
	Rml::Shutdown();
	state.reset();
}

bool load(const char* name, const char* path)
{
	if (!state || state->context == nullptr)
	{
		return false;
	}
	Rml::ElementDocument* document = state->context->LoadDocument(path);
	if (document == nullptr)
	{
		TraceLog(LOG_ERROR, "RmlUi: could not load the document %s", path);
		return false;
	}
	state->documents[name] = document;
	return true;
}

void show(const char* name)
{
	if (Rml::ElementDocument* document = findDocument(name))
	{
		document->Show();
	}
}

void hide(const char* name)
{
	if (Rml::ElementDocument* document = findDocument(name))
	{
		document->Hide();
	}
}

void onClick(const char* name, const char* elementId, std::function<void()> callback)
{
	Rml::ElementDocument* document = findDocument(name);
	if (document == nullptr)
	{
		return;
	}
	Rml::Element* element = document->GetElementById(elementId);
	if (element == nullptr)
	{
		TraceLog(LOG_WARNING, "RmlUi: element #%s not found in %s", elementId, name);
		return;
	}
	state->listeners.push_back(std::make_unique<CallbackListener>(std::move(callback)));
	element->AddEventListener("click", state->listeners.back().get());
}

void update()
{
	if (!state || state->context == nullptr)
	{
		return;
	}
	Rml::Context* context = state->context;

	const int width = GetScreenWidth();
	const int height = GetScreenHeight();
	if (width != state->width || height != state->height)
	{
		state->width = width;
		state->height = height;
		context->SetDimensions(Rml::Vector2i(width, height));
		applyScale(context, height, state->baseHeight);
	}

	context->ProcessMouseMove(GetMouseX(), GetMouseY(), 0);
	const int buttons[] = {MOUSE_BUTTON_LEFT, MOUSE_BUTTON_RIGHT, MOUSE_BUTTON_MIDDLE};
	for (int index = 0; index < 3; ++index)
	{
		if (IsMouseButtonPressed(buttons[index]))
		{
			context->ProcessMouseButtonDown(index, 0);
		}
		if (IsMouseButtonReleased(buttons[index]))
		{
			context->ProcessMouseButtonUp(index, 0);
		}
	}
	const float wheel = GetMouseWheelMove();
	if (wheel != 0.0f)
	{
		context->ProcessMouseWheel(Rml::Vector2f(0.0f, -wheel), 0);
	}

	context->Update();
}

void render()
{
	if (!state || state->context == nullptr)
	{
		return;
	}

	// RmlUi geometry has no fixed winding and uses premultiplied alpha
	rlDrawRenderBatchActive();
	rlDisableBackfaceCulling();
	BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
	state->context->Render();
	EndBlendMode();
	rlDrawRenderBatchActive();
	rlEnableBackfaceCulling();
}

} // namespace ui
