#pragma once
#include "EngineInstance.h"

#define VK_CHECK(x) do { VkResult err = x; if (err) { std::cerr << "Vulkan error: " << err << "\n"; throw std::runtime_error("Vulkan init failed"); } } while (0)

VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
	VkDebugUtilsMessageTypeFlagsEXT messageType,
	const VkDebugUtilsMessengerCallbackDataEXT * pCallbackData, void* pUserData) {
	std::cerr << "[Validation] " << pCallbackData->pMessage << "\n";
	return VK_FALSE;
}

void EngineInstance::createWindow() {
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
		throw std::runtime_error("sdl init failed");

	window = SDL_CreateWindow(
		initConfig.windowTitle, 0, 0, initConfig.windowWidth, initConfig.windowHeight,
		SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN |
		(initConfig.windowFullscreen ? SDL_WINDOW_FULLSCREEN : 0)
	);

	if (!window)
		throw std::runtime_error("failed to create window");
}
void EngineInstance::createVulkanInstance() {
	VkApplicationInfo appInfo{};
	appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	appInfo.pEngineName = "tower_engine";
	appInfo.engineVersion = ENGINE_VERSION;
	appInfo.pApplicationName = initConfig.appName;
	appInfo.applicationVersion = initConfig.appVersion;
	appInfo.apiVersion = VK_API_VERSION_1_4;

	VkInstanceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &appInfo;

	uint32_t sdlExtensionCount = 0;
	if (SDL_Vulkan_GetInstanceExtensions(window, &sdlExtensionCount, NULL)) {
		std::string err = SDL_GetError();
		throw std::runtime_error("failed to get sdl extensions: " + err);
	}
	const char** sdlExtensions = (const char**)malloc(sdlExtensionCount * sizeof(const char*));
	if (SDL_Vulkan_GetInstanceExtensions(window, &sdlExtensionCount, sdlExtensions)) {
		std::string err = SDL_GetError();
		throw std::runtime_error("failed to get sdl extensions: " + err);
	}

	std::vector<const char*> extensions(sdlExtensions, sdlExtensions + sdlExtensionCount);
	if (true) extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

	createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
	createInfo.ppEnabledExtensionNames = extensions.data();
	createInfo.enabledLayerCount = enableValidationLayers ? validationLayers.size() : 0;
	createInfo.ppEnabledLayerNames = enableValidationLayers ? validationLayers.data() : nullptr;

	VK_CHECK(vkCreateInstance(&createInfo, nullptr, &instance));
}
void EngineInstance::setupDebugMessenger() {
	if (!enableValidationLayers) return;
	VkDebugUtilsMessengerCreateInfoEXT createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
	createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
	createInfo.pfnUserCallback = debugCallback;
	VK_CHECK(vkCreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger));
}