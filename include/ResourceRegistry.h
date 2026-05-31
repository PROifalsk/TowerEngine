#pragma once

#include <vulkan/vulkan.h>
#include "stb_image.h"

#include <deque>
#include <iostream>
#include <string>


struct Texture {
	VkImage image = VK_NULL_HANDLE;
	VkDeviceMemory memory = VK_NULL_HANDLE;
	uint32_t width = 0, height = 0;
};

class ResourceRegistry {
	std::deque<Texture> textures;

public: 
	uint32_t loadMesh(std::string path);
	uint32_t loadShader(std::string path);
	uint32_t loadTexture(VkDevice device,
		VkPhysicalDevice physicalDevice,
		VkCommandPool commandPool,
		VkQueue graphicsQueue,
		std::string path);

	inline Texture& getTexture(uint32_t id) {
		return textures[id];
	}
};