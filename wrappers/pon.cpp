#include "pon.h"

void Pon::setTexture(LTexture* texture)
{
    gPonTexture[0] = texture;
    gPonTexture[1] = texture + 1;
    gPonTexture[2] = texture + 2;
    gPonTexture[3] = gPonTexture[1];
}

void Pon::render(int frame)
{
    int mPosX = (SCREEN_WIDTH - PON_WIDTH) / 2;
    gPonTexture[frame]->render(mPosX, mPosY);
}