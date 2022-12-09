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
			for (int i = 0; i < LSounds::SOUNDS_MAX+1; i++)
			{
				std::cout<<sounds[i].getSoundPath(static_cast<LSounds::Sounds>(i)) <<"\n";
			}
			//Main loop flag
			bool quit = false;

			//Event handler
			SDL_Event e;

			//Angle of rotation
			double degrees = 0;

			//Flip type
			SDL_RendererFlip flipType = SDL_FLIP_NONE;

			Textures currentTexture = PROMPT21;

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
						switch (e.key.keysym.sym)
						{
							//Play high sound effect
						case SDLK_1:
							sounds[LSounds::HIGH21].playChunk();
							break;

							//Play medium sound effect
						case SDLK_2:
							sounds[LSounds::MEDIUM21].playChunk();
							break;

							//Play low sound effect
						case SDLK_3:
							sounds[LSounds::LOW21].playChunk();
							break;

							//Play scratch sound effect
						case SDLK_4:
							sounds[LSounds::SCRATCH21].playChunk();
							break;
						case SDLK_9:
							sounds[LSounds::MUSIC21].playMusic();
							break;

						case SDLK_0:
							//Stop the music
							Mix_HaltMusic();
							LSounds::clearCurrentMusic();
							break;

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
	}
	//Free resources and close SDL
	//closeTTF(&gTextTexture,gRenderer,gWindow);

	//quit mixer
	freeSounds(&sounds);
	Mix_Quit();

	//quit window
	closeTextures(&textures,gRenderer, gWindow);

	return 0;
}

