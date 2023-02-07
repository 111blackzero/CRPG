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
	PON_L,
	PON_M,
	PON_R,
	ATK_L,
	ATK_M,
	ATK_R,
	COUNTER_L,
	COUNTER_M,
	COUNTER_R,
	DMG_L,
	DMG_M,
	DMG_R,
	Textures_MAX,
};

enum Enemy
{
	IDLE,
	ATK,
	COUNTER,
	DMG,
	Enemy_MAX,
};

//敵、自分の動き
enum Actions
{
	ENEMY_APPEARED,
	ENEMY_ATK,
	ENEMY_COUNTER_POSTURE,
	ENEMY_COUNTER,
	ENEMY_IDLE,
	PLAYER_ATK,
	PLAYER_DEFENSE,
	PLAYER_ACCUMULATE_STRENGTH,
	WIN,
	GAME_OVER,
	Actions_MAX,
};

extern SDL_Renderer* gRenderer;

//Globally used font
extern TTF_Font* gFont;
const int fontSize = 48;