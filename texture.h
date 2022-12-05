#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include "global.h"

// wrapper class for texture
class LTexture
{
	public:
		//initialize variables
		LTexture();
		
		//Deallocates memory
		~LTexture();

		//loads from specific path
		bool loadFromFile(std::string path);

		//deallocates structure
		void free();

		//Set color modulation
		void setColor(Uint8 red, Uint8 green, Uint8 blue);

		//Set blending
		void setBlendMode(SDL_BlendMode blending);

		//Set alpha modulation
		void setAlpha(Uint8 alpha);

		//Renders texture at given point
		void render(int x, int y, SDL_Rect* clip = NULL);

		//gets image dimenson
		int getWidth();
		int getHeight();

	private:
        //The actual hardware texture
        SDL_Texture* mTexture;

        //Image dimensions
        int mWidth;
        int mHeight;

};