#include <SDL2/SDL.h>
#include <vulkan/vulkan.h>
#include <SDL2/SDL_vulkan.h>
#include <iostream>
#include <string>
#include <stdlib.h>

struct WindowInitContext {
	std::string title = "TowerEngine";

	int x = 0;
	int y = 0;
	int width = 640;
	int height = 480;

	bool fullscreen = false;

	WindowInitContext() = default;
	~WindowInitContext() = default;
};