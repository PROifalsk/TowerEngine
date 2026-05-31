#define EXPORT __declspec(dllexport)

#include <SDL2/SDL.h>

extern "C"
{
	EXPORT int initializeCore();
}
