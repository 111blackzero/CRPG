#pragma once
#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include <cmath>
#include <iostream>
#include "../global.h"

class LText
{
public:
	//initialize variables
	LText();

	//Deallocates memory
	~LText();

	//Creates image from font string
	bool loadText(const char* text, SDL_Color textcolor);

	//deallocates structure
	void free();

	//Set color modulation
	void setColor(Uint8 red, Uint8 green, Uint8 blue);

	//Set blending
	void setBlendMode(SDL_BlendMode blending);

	//Set alpha modulation
	void setAlpha(Uint8 alpha);

	//Renders texture at given point
	void renderText(int frame);

	//テキストボックスを表示
	void LText::renderTextbox();

	//gets image dimenson
	int getWidth();
	int getHeight();

private:
	//textのtexture
	SDL_Texture* mText;

	//Image dimensions
	int mWidth;
	int mHeight;
};