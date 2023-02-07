#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL_mixer.h>

#include <SDL_ttf.h>
#include "../global.h"
#include <iostream>
#include <vector>
#include "texture.h"
#include "sounds.h"
#include "LWindow.h"

bool init(SDL_Window*& gWindow, SDL_Surface*& gScreenSurface);

bool init(SDL_Window*& gWindow, SDL_Renderer*& gRenderer);

bool init(LWindow& gWindow, SDL_Renderer*& gRenderer);


bool loadMediaPNG(SDL_Surface*& gPNGSurface, SDL_Surface* const& gScreenSurface);

void closePNG(SDL_Surface*& gPNGSurface, SDL_Window*& gWindow);

bool loadMediaTexture(SDL_Texture*& gTexture, SDL_Renderer* const& gRenderer);
//Loads individual image as texture
SDL_Texture* loadTexture(std::string path, SDL_Renderer* const& gRenderer);

void closeTexture(SDL_Texture*& gTexture, SDL_Renderer*& gRenderer, SDL_Window*& gWindow);

void closeTextures(std::vector<LTexture>* textures, SDL_Renderer*& gRenderer, SDL_Window*& gWindow);

void closeTextures(std::vector<LTexture>* textures, SDL_Renderer*& gRenderer, LWindow& gWindow);

bool LoadTextures(std::vector<LTexture>* textures);

bool loadSounds(std::vector<LSounds>* sounds);

void freeSounds(std::vector<LSounds>* sounds);

void close(SDL_Renderer*& gRenderer, SDL_Window*& gWindow);

#if defined(SDL_TTF_MAJOR_VERSION)
bool loadMediaTTF(LTexture* texture);

void closeTTF(LTexture* texture, SDL_Renderer*& gRenderer, SDL_Window*& gWindow);
#endif

char* getFontPath();

char* getText(Text text);

Text parseEnemyAction(std::string action);

Text parsePlayerAction(std::string action);

Text parseTurnOutcome(Text enemyAction, Text playerAction);