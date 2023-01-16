//Using SDL and standard IO
#include "main.h"


//The window renderer
SDL_Renderer* gRenderer = NULL;

LTexture gPromptTextTexture;
TTF_Font* gFont = NULL;


int main(int argc, char* args[])
{
	//Our custom window
	LWindow gWindow;

	//Scene textures
	// LTexture gFooTexture;
	// LTexture gBackgroundTexture;
	std::vector<LTexture> textures;

	//Rendered texture
	LTexture gTextTexture;
	LTexture gTimeTextTexture;
	LTexture gStartPromptTexture;
	LTexture gPausePromptTexture;

	//The music that will be played
	std::vector<LSounds> sounds;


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
			printf("Failed to load textures!\n");
		}
		else if (!loadSounds(&sounds))
		{
			printf("Failed to load sounds!\n");
		}
		else
		{
			gFont = TTF_OpenFont("resources/22/lazy.ttf", 28);
			if (gFont == NULL)
			{
				printf("Failed to load lazy font! SDL_ttf Error: %s\n", TTF_GetError());
			}
			else
			{
				//Set text color as black
				SDL_Color textColor = { 0, 0, 0, 255 };


				//Load stop prompt texture
				if (!gStartPromptTexture.loadFromRenderedText("Press S to Start or Stop the Timer", textColor))
				{
					printf("Unable to render start/stop prompt texture!\n");
				}

				//Load pause prompt texture
				if (!gPausePromptTexture.loadFromRenderedText("Press P to Pause or Unpause the Timer", textColor))
				{
					printf("Unable to render pause/unpause prompt texture!\n");
				}

				for (int i = 0; i < LSounds::SOUNDS_MAX + 1; i++)
				{
					std::cout << sounds[i].getSoundPath(static_cast<LSounds::Sounds>(i)) << "\n";
				}
				//Main loop flag
				bool quit = false;

				//Event handler
				SDL_Event e;

				//The dot that will be moving around on the screen
				Dot dot;
				dot.setTexture(&(textures[DOT26]));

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

						//Handle window events
						gWindow.handleEvent(e);
						//Handle input for the dot
						dot.handleEvent(e);

					}

					//Move the dot
					dot.move();

					//Clear screen
					SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
					SDL_RenderClear(gRenderer);

					//Render objects
					dot.render();

					//Update screen
					SDL_RenderPresent(gRenderer);
				}

			}

		}
	}
	//Free resources and close SDL
	//closeTTF(&gTextTexture,gRenderer,gWindow);

	//quit mixer
	freeSounds(&sounds);
	Mix_Quit();
	TTF_Quit();

	//quit window
	closeTextures(&textures,gRenderer, gWindow);

	return 0;
}

