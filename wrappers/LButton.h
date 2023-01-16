#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <SDL_ttf.h>
#include <cmath>
#include <iostream>
#include "../global.h"
#include "texture.h"

//The mouse button
class LButton
{
public:
    //Initializes internal variables
    LButton();

    //Sets top left position
    void setPosition(int x, int y);

    //Handles mouse event
    void handleEvent(SDL_Event* e);

    //Shows button sprite
    void render();

    //set sprite sheet
    void setSpriteSheet(LTexture* texture);

    //set sprite clips
    void setSpriteClips(SDL_Rect* clips);

    //get sprite sheet
    LTexture* getSpriteSheet();

    //get sprite clips
    SDL_Rect* getSpriteClips();

    enum LButtonSprite
    {
        BUTTON_SPRITE_MOUSE_OUT = 0,
        BUTTON_SPRITE_MOUSE_OVER_MOTION = 1,
        BUTTON_SPRITE_MOUSE_DOWN = 2,
        BUTTON_SPRITE_MOUSE_UP = 3,
        BUTTON_SPRITE_TOTAL = 4
    };

private:


    //Top left position
    SDL_Point mPosition;

    //Currently used global sprite
    LButtonSprite mCurrentSprite;

    //sprite sheet used for button
    LTexture* mSpriteSheet = NULL;

    //sprite clips 
    SDL_Rect* mSpriteClips = NULL;

};