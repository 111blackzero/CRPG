#pragma once
#include <SDL.h>
#include <SDL_image.h>

#include "global.h"
#include <iostream>

bool init(SDL_Window*& gWindow, SDL_Surface*& gScreenSurface);

SDL_Surface* loadSurface(std::string path, SDL_Surface* const& gScreenSurface);

bool loadMedia(SDL_Surface** gKeyPressSurfaces, SDL_Surface* const& gScreenSurface);

void close(SDL_Surface** gKeyPressSurfaces, SDL_Window*& gWindow);