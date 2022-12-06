#pragma once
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

enum Textures
{
	FOO,
	DOTS,
	FADEIN,
	FADEOUT,
	ANIMATION14,
	ARROW,
	BACKGROUND,
	Textures_MAX=BACKGROUND
};


extern SDL_Renderer* gRenderer;

//Globally used font
extern TTF_Font* gFont;