#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <SDL_ttf.h>
#include <cmath>
#include <iostream>
#include "../global.h"
#include "texture.h"
#include <sstream>

class LWindow
{
public:
    //Intializes internals
    LWindow();

    //Creates window
    bool init();

    //Creates renderer from internal window
    SDL_Renderer* createRenderer();

    //Handles window events
    void handleEvent(SDL_Event& e);

    //Deallocates internals
    void free();

    //Window dimensions
    int getWidth();
    int getHeight();

    //Window focii
    bool hasMouseFocus();
    bool hasKeyboardFocus();
    bool isMinimized();

private:
    //Window data
    SDL_Window* mWindow;

    //Window dimensions
    int mWidth;
    int mHeight;

    //Window focus
    bool mMouseFocus;
    bool mKeyboardFocus;
    bool mFullScreen;
    bool mMinimized;
};