#pragma once
#include <SDL.h>
#include <SDL_ttf.h>

//Screen dimension constants
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

//Button constants
const int BUTTON_WIDTH = 300;
const int BUTTON_HEIGHT = 200;
const int TOTAL_BUTTONS = 4;

//テキストボックス
const int outlineWidth = 3;
extern SDL_Rect insideTextbox;
extern SDL_Rect outsideTextbox;

//敵
const int PON_WIDTH = SCREEN_WIDTH / 4;
const int mPosY = SCREEN_HEIGHT / 20;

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
	BUTTON17,
	PRESS18,
	DOWN18,
	LEFT18,
	RIGHT18,
	UP18,
	PROMPT21,
	DOT26,
	WINDOW35,

	RAKKYO_L,
	RAKKYO_M,
	RAKKYO_R,
	BACKGROUND,
	Textures_MAX=BACKGROUND
};

//ゲーム内のテキスト用
enum Text
{
	ENEMY_APPEARED,
	ENEMY_OFFENSIVE_POSTURE,
	TEXT_LENGTH,
};

extern SDL_Renderer* gRenderer;

//Globally used font
extern TTF_Font* gFont;
const int fontSize = 48;