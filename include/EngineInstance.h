#pragma once

#include <glad/glad.h>
#include <SDL.h>

#include <iostream>
#include <stdexcept>
#include <string>
#include <memory>
#include <vector>

struct EngineInitContext {
	std::string windowTitle = "window_title";
	uint32_t windowWidth = 0, windowHeight = 0;
	bool windowFullscreen = false;
};

class EngineInstance {
private:
	EngineInitContext initContext;
	std::string last_error = "";

	SDL_Window* window = nullptr;
	SDL_GLContext gl_context = nullptr;
	bool video_sys_ready = false;

	std::vector<SDL_Event> frame_events;

public:
	inline void setWindowInitContext(EngineInitContext* context) {
		initContext = *context;
	}
	inline std::string getLastError() {
		return last_error;
	}

	int initWindow();
	void discard();

	int updateWindow();

	const void* getEventPtr();
	int32_t getEventCount();
};