#pragma once
#include "EngineInstance.h"

int EngineInstance::initWindow() {
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		last_error = "[FATAL]: SDL_Init failed: " + std::string(SDL_GetError());
		std::cerr << last_error << std::endl;
		return -1;
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	uint32_t flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL;
	if (initContext.windowFullscreen) flags |= SDL_WINDOW_FULLSCREEN;

	window = SDL_CreateWindow(initContext.windowTitle.c_str(), 100, 100,
		initContext.windowWidth, initContext.windowHeight, flags);

	if (!window) {
		SDL_Quit();
		last_error = "[FATAL]: SDL_CreateWindow failed" + std::string(SDL_GetError());
		std::cerr << last_error << std::endl;
		return -1;
	}

	gl_context = SDL_GL_CreateContext(window);
	if (!gl_context) {
		SDL_DestroyWindow(window);
		SDL_Quit();

		last_error = "[FATAL]: SDL_GL_CreateContext failed:" + std::string(SDL_GetError());
		std::cerr << last_error << std::endl;

		return -1;
	}

	if (!gladLoadGLLoader(static_cast<GLADloadproc>(SDL_GL_GetProcAddress))) {
		SDL_GL_DeleteContext(gl_context);
		SDL_DestroyWindow(window);
		SDL_Quit();

		last_error = "[FATAL]: GLAD init failed";
		std::cerr << last_error << std::endl;

		return -1;
	}

	std::cout << "[INFO]: OpenGL version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "[INFO]: GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION)
		<< std::endl;

	video_sys_ready = true;

	return 0;
}
void EngineInstance::discard() {
	
}

int EngineInstance::updateWindow() {
	frame_events.clear();
	SDL_Event event;
	while (SDL_PollEvent(&event)) frame_events.push_back(event);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	SDL_GL_SwapWindow(window);



	return 0;
}

const void* EngineInstance::getEventPtr() {
	return frame_events.data();
}
int32_t EngineInstance::getEventCount() {
	return static_cast<int32_t>(frame_events.size());
}