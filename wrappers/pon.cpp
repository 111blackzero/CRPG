#include "pon.h"

void Pon::setTexture(LTexture* dotTexture)
{
    gPonTexture[0] = dotTexture;
    gPonTexture[1] = dotTexture + 1;
    gPonTexture[2] = dotTexture + 2;
}

void Pon::render(int frame)
{
    int mPosX = (SCREEN_WIDTH - PON_WIDTH) / 2;
    if (frame == 3) { frame = 1; };
    gPonTexture[frame]->render(mPosX, mPosY);
}