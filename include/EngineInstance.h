#pragma once

#include <string>
#include <vulkan/vulkan.h>
#include <SDL.h>
#include <SDL_vulkan.h>
#include <glm.hpp>

#include "ResourceRegistry.h"

#define ENGINE_VERSION VK_MAKE_VERSION(0, 0, 0)

struct EngineInitializeConfig {
	const char* windowTitle;
	int windowWidth;
	int windowHeight;
	bool windowFullscreen;

	const char* appName;
	uint32_t appVersion;

	EngineInitializeConfig() = default;
	~EngineInitializeConfig() = default;
};

class EngineInstance {
private:
	const bool enableValidationLayers = true;
	const std::vector<const char*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
	const std::vector<const char*> deviceExtensions = {
		VK_KHR_SWAPCHAIN_EXTENSION_NAME,
		VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME // Явное включение (в Vulkan 1.3 уже в ядре)
	};

	EngineInitializeConfig initConfig = EngineInitializeConfig();
public:
	EngineInstance() {

	}
	~EngineInstance() {

	}

	int32_t setInitConfig(void* config);

	int32_t initialize();
	int32_t discard();

	const char* getMessage();

	SDL_Window* window = nullptr;
	VkInstance instance = VK_NULL_HANDLE;
	VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
	VkPhysicalDevice phDevice = VK_NULL_HANDLE;
	VkDevice lgDevice = VK_NULL_HANDLE;
	VkQueue graphicsQueue = VK_NULL_HANDLE, presentQueue = VK_NULL_HANDLE;
	VkSurfaceKHR surface = VK_NULL_HANDLE;
	VkSwapchainKHR swapchain = VK_NULL_HANDLE;

private:
	void createWindow();
	void createVulkanInstance();
	void setupDebugMessenger();
};