//Using SDL and standard IO
#include "main.h"


//The window renderer
SDL_Renderer* gRenderer = NULL;

TTF_Font* gFont = NULL;

int main(int argc, char* args[])
{
	//The window we'll be rendering to
	SDL_Window* gWindow = NULL;

	//Scene textures
	// LTexture gFooTexture;
	// LTexture gBackgroundTexture;
	std::vector<LTexture> textures;

	//Rendered texture
	LTexture gTextTexture;

	//Modulation components
	Uint8 r = 255;
	Uint8 g = 255;
	Uint8 b = 255;
	Uint8 a = 255;

	//Start up SDL and create window
	if (!init(gWindow, gRenderer))
	{
		printf("Failed to initialize!\n");
	}
	else
	{
		//Load media
		if (!LoadTextures(&textures))
		{
			printf("Failed to load media!\n");
		}
		else
		{
			//Main loop flag
			bool quit = false;

			//Event handler
			SDL_Event e;

			//Angle of rotation
			double degrees = 0;

			//Flip type
			SDL_RendererFlip flipType = SDL_FLIP_NONE;

			LButton* gButtons = new LButton[TOTAL_BUTTONS];

			SDL_Rect gSpriteClips[BUTTON_SPRITE_TOTAL];

			//Set sprites
			for (int i = 0; i < BUTTON_SPRITE_TOTAL; ++i)
			{
				gSpriteClips[i].x = 0;
				gSpriteClips[i].y = i * 200;
				gSpriteClips[i].w = BUTTON_WIDTH;
				gSpriteClips[i].h = BUTTON_HEIGHT;
			}

			//Set buttons in corners
			gButtons[0].setPosition(0, 0);
			gButtons[1].setPosition(SCREEN_WIDTH - BUTTON_WIDTH, 0);
			gButtons[2].setPosition(0, SCREEN_HEIGHT - BUTTON_HEIGHT);
			gButtons[3].setPosition(SCREEN_WIDTH - BUTTON_WIDTH, SCREEN_HEIGHT - BUTTON_HEIGHT);

			for (int i = 0; i <TOTAL_BUTTONS; ++i)
			{
				gButtons[i].setSpriteSheet(&(textures[BUTTON17]));
				gButtons[i].setSpriteClips(&(gSpriteClips[i]));
			}

			//While application is running
			while (!quit)
			{
				//Handle events on queue
				while (SDL_PollEvent(&e) != 0)
				{
					//User requests quit
					if (e.type == SDL_QUIT)
					{
						quit = true;
					}

					//Handle button events
					for (int i = 0; i < TOTAL_BUTTONS; i++)
					{
						gButtons[i].handleEvent(&e);
					}
				}

				//Clear screen
				SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
				SDL_RenderClear(gRenderer);

				//Render buttons
				for (int i = 0; i < TOTAL_BUTTONS; i++)
				{
					gButtons[i].render();
				}

				//Update screen
				SDL_RenderPresent(gRenderer);
			}


			//dealloc memory
			delete[] gButtons;
		}
	}
	//Free resources and close SDL
	closeTTF(&gTextTexture,gRenderer,gWindow);


	return 0;
}

