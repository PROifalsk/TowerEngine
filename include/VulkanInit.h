#pragma once

#include <vulkan/vulkan.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>

#include <iostream>
#include <vector>
#include <string>

#define VK_CHECK(expr) do { VkResult res = (expr); if (res != VK_SUCCESS) throw std::runtime_error("Vulkan failed: " #expr); } while(0)

constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;
#ifndef NDEBUG
constexpr bool ENABLE_VALIDATION_LAYERS = true;
#else
constexpr bool ENABLE_VALIDATION_LAYERS = false;
#endif

struct VulkanInitContext {

};

class VulkanInit {
public:
    bool init();
    void run();
//    void cleanup();

private:
//	void createInstance();
//	void setupDebugMessenger();

//	void createSurface();
//	void pickPhysicalDevice();
//	void createLogicalDevice();

//	void createSwapchain();
//	void createImageViews();
//	void recreateSwapchain();

//	void createRenderPass();
//	void createPipeline();
//	void createFramebuffers();

//	void createCommandPool();
//	void createCommandBuffers();
//	void createSyncObjects();

//	void createVertexBuffer();
//	void copyBuffer(VkBuffer src, VkBuffer dst, VkDeviceSize size);

//	void drawFrame();
//	void recordCommandBuffer(VkCommandBuffer cb, uint32_t imageIndex);
	std::vector<uint32_t> loadSPIRV(const std::string& path);

    SDL_Window* window = nullptr;
    VkInstance instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue graphicsQueue = VK_NULL_HANDLE, presentQueue = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    std::vector<VkImage> swapchainImages;
    std::vector<VkImageView> swapchainImageViews;
    VkFormat swapchainImageFormat;
    VkExtent2D swapchainExtent;
    VkRenderPass renderPass = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    VkPipeline graphicsPipeline = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> swapchainFramebuffers;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    std::vector<VkCommandBuffer> commandBuffers;
    std::vector<VkSemaphore> imageAvailableSem, renderFinishedSem;
    std::vector<VkFence> inFlightFences;
    uint32_t currentFrame = 0;
    VkBuffer vertexBuffer = VK_NULL_HANDLE;
    VkDeviceMemory vertexBufferMem = VK_NULL_HANDLE;

    struct QueueFamilyIndices {
        uint32_t graphics = UINT32_MAX;
        uint32_t present = UINT32_MAX;
        bool isComplete() const {
            return graphics != UINT32_MAX && present != UINT32_MAX;
        }
    };
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice dev);
    bool checkDeviceExtensionSupport(VkPhysicalDevice dev);
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags flags);
};