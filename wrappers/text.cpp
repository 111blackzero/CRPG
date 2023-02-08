#include "text.h"

LText::LText()
{
    //Initialize
    mText = NULL;
    mWidth = 0;
    mHeight = 0;
}

LText::~LText()
{
    //Deallocate
    free();
}

bool LText::loadText(const char* text, SDL_Color textColor)
{
    //Get rid of preexisting texture
    free();

    //Render text surface
    SDL_Surface* textSurface = TTF_RenderUTF8_Solid_Wrapped(gFont, text, textColor,fontSize*8);
    if (textSurface == NULL)
    {
        printf("Unable to render text surface! SDL_ttf Error: %s\n", TTF_GetError());
    }
    else
    {
        //Create texture from surface pixels
        mText = SDL_CreateTextureFromSurface(gRenderer, textSurface);
        if (mText == NULL)
        {
            printf("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        }
        else
        {
            //Get image dimensions
            mWidth = textSurface->w;
            mHeight = textSurface->h;
        }

        //Get rid of old surface
        SDL_FreeSurface(textSurface);
    }

    //Return success
    return mText != NULL;
}

void LText::free()
{

    //Free texture if it exists
    if (mText != NULL)
    {
        SDL_DestroyTexture(mText);
        mText = NULL;
        mWidth = 0;
        mHeight = 0;
    }
}

//テキストを描画
void LText::renderText(int frame)
{
    SDL_Rect clip;
    clip.x = 0;
    clip.y = 0;
    clip.w = (frame * fontSize <= getWidth())? frame * fontSize : getWidth();
    clip.h = getHeight();

    //Set rendering space and render to screen
    SDL_Rect renderQuad = { insideTextbox.x * 2 , insideTextbox.y + (insideTextbox.h - getHeight()) / 2 , clip.w, clip.h };

    //Render to screen
    SDL_RenderCopy(gRenderer, mText, &clip, &renderQuad);
}

//テキストボックスを描画
void LText::renderTextbox()
{
    SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 255);
    SDL_RenderFillRect(gRenderer, &outsideTextbox);
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
    SDL_RenderFillRect(gRenderer, &insideTextbox);
}

void LText::setBlendMode(SDL_BlendMode blending)
{
    //Set blending function
    SDL_SetTextureBlendMode(mText, blending);
}

void LText::setAlpha(Uint8 alpha)
{
    //Modulate texture alpha
    SDL_SetTextureAlphaMod(mText, alpha);
}

void LText::setColor(Uint8 red, Uint8 green, Uint8 blue)
{
    //Modulate texture
    SDL_SetTextureColorMod(mText, red, green, blue);
}

int LText::getWidth()
{
    return mWidth;
}

int LText::getHeight()
{
    return mHeight;
}
