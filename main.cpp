//Using SDL and standard IO
#include "main.h"


//The window renderer
SDL_Renderer* gRenderer = NULL;

int main(int argc, char* args[])
{
	//The window we'll be rendering to
	SDL_Window* gWindow = NULL;

	//The surface contained by the window
	SDL_Surface* gScreenSurface = NULL;


	//Current displayed texture
	SDL_Texture* gTexture = NULL;

	//Scene textures
	// LTexture gFooTexture;
	// LTexture gBackgroundTexture;
	std::vector<LTexture> textures;

	//Scene sprites
	SDL_Rect gSpriteClips[4];
	//Set top left sprite
	gSpriteClips[0].x = 0;
	gSpriteClips[0].y = 0;
	gSpriteClips[0].w = 100;
	gSpriteClips[0].h = 100;

	//Set top right sprite
	gSpriteClips[1].x = 100;
	gSpriteClips[1].y = 0;
	gSpriteClips[1].w = 100;
	gSpriteClips[1].h = 100;

	//Set bottom left sprite
	gSpriteClips[2].x = 0;
	gSpriteClips[2].y = 100;
	gSpriteClips[2].w = 100;
	gSpriteClips[2].h = 100;

	//Set bottom right sprite
	gSpriteClips[3].x = 100;
	gSpriteClips[3].y = 100;
	gSpriteClips[3].w = 100;
	gSpriteClips[3].h = 100;
	//LTexture gSpriteSheetTexture;

	//Modulation components
	Uint8 r = 255;
	Uint8 g = 255;
	Uint8 b = 255;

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


			//While application is running
			while (!quit)
			{  //Handle events on queue
				while (SDL_PollEvent(&e) != 0)
				{
					//User requests quit
					if (e.type == SDL_QUIT)
					{
						quit = true;
					}
					//On keypress change rgb values
					else if (e.type == SDL_KEYDOWN)
					{
						switch (e.key.keysym.sym)
						{
							//Increase red
						case SDLK_q:
							r += 32;
							break;

							//Increase green
						case SDLK_w:
							g += 32;
							break;

							//Increase blue
						case SDLK_e:
							b += 32;
							break;

							//Decrease red
						case SDLK_a:
							r -= 32;
							break;

							//Decrease green
						case SDLK_s:
							g -= 32;
							break;

							//Decrease blue
						case SDLK_d:
							b -= 32;
							break;
						}
					}
					
				}

				//Clear screen
				SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
				SDL_RenderClear(gRenderer);


				textures[DOTS].setColor(r, g, b);
				//Render top left sprite
				textures[DOTS].render(0, 0, &gSpriteClips[0]);

				//Render top right sprite
				textures[DOTS].render(SCREEN_WIDTH - gSpriteClips[1].w, 0, &gSpriteClips[1]);

				//Render bottom left sprite
				textures[DOTS].render(0, SCREEN_HEIGHT - gSpriteClips[2].h, &gSpriteClips[2]);

				//Render bottom right sprite
				textures[DOTS].render(SCREEN_WIDTH - gSpriteClips[3].w, SCREEN_HEIGHT - gSpriteClips[3].h, &gSpriteClips[3]);


				//Update screen
				SDL_RenderPresent(gRenderer);
			}
		}
	}
	//Free resources and close SDL
	closeTextures(&textures,gRenderer,gWindow);


	return 0;
}

