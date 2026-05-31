#pragma once

#include "VulkanInit.h"

const std::vector<const char*> VALIDATION_LAYERS = { "VK_LAYER_KHRONOS_validation" };
const std::vector<const char*> DEVICE_EXTENSIONS = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

bool VulkanInit::init() {

	try {
		//createInstance();
		//setupDebugMessenger();
		//createSurface();
		//pickPhysicalDevice();
		//createLogicalDevice();
		//createSwapchain();
		//createImageViews();
		//createRenderPass();
		//createPipeline();
		//createFramebuffers();
		//createCommandPool();
		//createVertexBuffer(); // Staging -> Device Local
		//createCommandBuffers();
		//createSyncObjects();
	}
	catch (const std::exception& e) {
		std::cout << "[FATAL]: " << e.what() << std::endl;
		//cleanup();
		return false;
	}
	return true;
}
void VulkanInit::run() {
	SDL_Event e;
	bool running = true;
	while (running) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) running = false;
			else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_RESIZED) {
				vkDeviceWaitIdle(device);
				//recreateSwapchain();
			}
		}
		//drawFrame();
	}
	vkDeviceWaitIdle(device);
}