#pragma once

#include <SDL.h>
#include "../global.h"
#include "texture.h"


class Pon
{
    public: 
        void setTexture(LTexture * dotTexture);

        //Shows the dot on the screen
        void render(int frame);

    private:
        LTexture* gPonTexture[4];
 };
