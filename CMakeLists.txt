# requires VULKAN SDK, include sdl2 and glm

cmake_minimum_required (VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("TowerEngine")

set(VULKAN_ROOT "C:/VulkanSDK/1.4.350.0") # VULKAN SDK root folder
if(DEFINED ENV{VULKAN_SDK})
    set(VULKAN_ROOT $ENV{VULKAN_SDK})
endif()

file(TO_CMAKE_PATH "${VULKAN_ROOT}" VULKAN_ROOT)

find_package(Vulkan REQUIRED)

add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "${VULKAN_ROOT}/Include/glm")

add_library(SDL2 INTERFACE)
target_include_directories(SDL2 INTERFACE "${VULKAN_ROOT}/Include/SDL2")
target_link_libraries(SDL2 INTERFACE "${VULKAN_ROOT}/Lib/SDL2.lib")

add_library (TowerEngine SHARED
	"thirdparty/stb_image.h"	

	"include/TowerEngine.h"
	"src/TowerEngine.cpp"
	"include/VulkanInit.h"
	"src/VulkanInit.cpp"
	"include/WindowSystem.h"
	"src/WindowSystem.cpp"
	
	"include/ResourceRegistry.h"
	"src/ResourceRegistry.cpp"
 "include/EngineInstance.h" "src/EngineInstance.cpp")

target_include_directories(TowerEngine PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
	"${CMAKE_CURRENT_SOURCE_DIR}/thirdparty"
)

target_link_libraries(TowerEngine PRIVATE
	Vulkan::Vulkan
	SDL2
	glm
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TowerEngine PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
