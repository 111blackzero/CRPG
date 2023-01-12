//Using SDL and standard IO
#include "main.h"


//The window renderer
SDL_Renderer* gRenderer = NULL;

LTexture gPromptTextTexture;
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

				//The application timer
				LTimer timer;

				//In memory text stream
				std::stringstream timeText;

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
						else if (e.type == SDL_KEYDOWN)
						{
							//Start/stop
							if (e.key.keysym.sym == SDLK_s)
							{
								if (timer.isStarted())
								{
									timer.stop();
								}
								else
								{
									timer.start();
								}
							}
							//Pause/unpause
							else if (e.key.keysym.sym == SDLK_p)
							{
								if (timer.isPaused())
								{
									timer.unpause();
								}
								else
								{
									timer.pause();
								}
							}
						}

					}

					//Set text to be rendered
					timeText.str("");
					timeText << "Seconds since start time " << (timer.getTicks() / 1000.f);

					//Render text
					if (!gTimeTextTexture.loadFromRenderedText(timeText.str().c_str(), textColor))
					{
						printf("Unable to render time texture!\n");
					}

					//Clear screen
					SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
					SDL_RenderClear(gRenderer);

					//Render textures
					gStartPromptTexture.render((SCREEN_WIDTH - gStartPromptTexture.getWidth()) / 2, 0);
					gPausePromptTexture.render((SCREEN_WIDTH - gPausePromptTexture.getWidth()) / 2, gStartPromptTexture.getHeight());
					gTimeTextTexture.render((SCREEN_WIDTH - gTimeTextTexture.getWidth()) / 2, (SCREEN_HEIGHT - gTimeTextTexture.getHeight()) / 2);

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

