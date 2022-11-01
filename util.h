#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "global.h"
#include <iostream>

bool init(SDL_Window*& gWindow, SDL_Surface*& gScreenSurface);

bool loadMedia(SDL_Surface** gKeyPressSurfaces, SDL_Surface* const& gScreenSurface);

bool loadMediaPNG(SDL_Surface*& gPNGSurface, SDL_Surface* const& gScreenSurface);

void close(SDL_Surface** gKeyPressSurfaces, SDL_Window*& gWindow);

void closePNG(SDL_Surface*& gPNGSurface, SDL_Window*& gWindow);