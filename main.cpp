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

			Textures currentTexture = BACKGROUND;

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

					//Set texture based on current keystate
					const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);
					if (currentKeyStates[SDL_SCANCODE_UP])
					{
						currentTexture = UP18;
					}
					else if (currentKeyStates[SDL_SCANCODE_DOWN])
					{
						currentTexture = DOWN18;
					}
					else if (currentKeyStates[SDL_SCANCODE_LEFT])
					{
						currentTexture = LEFT18;
					}
					else if (currentKeyStates[SDL_SCANCODE_RIGHT])
					{
						currentTexture = RIGHT18;
					}
					else
					{
						currentTexture = PRESS18;
					}
				}

				//Clear screen
				SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
				SDL_RenderClear(gRenderer);

				//Render current texture
				textures[currentTexture].render(0, 0);

				//Update screen
				SDL_RenderPresent(gRenderer);
			}


		}
	}
	//Free resources and close SDL
	closeTTF(&gTextTexture,gRenderer,gWindow);


	return 0;
}

