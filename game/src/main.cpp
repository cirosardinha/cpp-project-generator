#include <filesystem>

#include "Window.h"
#include "raylib.h"

// the paths in the code are relative to the folder that contains resources/
static void useResourcesDirectory()
{
	namespace fs = std::filesystem;
	fs::path directory = GetApplicationDirectory();
	if (directory.filename().empty())
	{
		directory = directory.parent_path();
	}

	for (int level = 0; level < 4 && !directory.empty(); ++level)
	{
		std::error_code error;
		if (fs::is_directory(directory / "resources", error))
		{
			fs::current_path(directory, error);
			return;
		}
		directory = directory.parent_path();
	}
}

int main()
{
	useResourcesDirectory();
	Window window;
	window.run();
	return 0;
}
