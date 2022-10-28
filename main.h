#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <memory>


//Screen dimension constants
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;


//Key press surfaces constants
enum KeyPressSurfaces
{
	KEY_PRESS_SURFACE_DEFAULT,
	KEY_PRESS_SURFACE_UP,
	KEY_PRESS_SURFACE_DOWN,
	KEY_PRESS_SURFACE_LEFT,
	KEY_PRESS_SURFACE_RIGHT,
	KEY_PRESS_SURFACE_TOTAL
};

bool init(SDL_Window*& gWindow, SDL_Surface*& gScreenSurface);

SDL_Surface* loadSurface(std::string path, SDL_Surface* const& gScreenSurface);

bool loadMedia(SDL_Surface** gKeyPressSurfaces, SDL_Surface* const& gScreenSurface);

void close(SDL_Surface** gKeyPressSurfaces, SDL_Window*& gWindow);
