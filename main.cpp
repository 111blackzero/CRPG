//Using SDL and standard IO
#include "main.h"



int main(int argc, char* args[])
{
	//The window we'll be rendering to
	SDL_Window* gWindow = NULL;

	//The surface contained by the window
	SDL_Surface* gScreenSurface = NULL;

	SDL_Surface* gPNGSurface = NULL;


	//Start up SDL and create window
	if (!init(gWindow, gScreenSurface))
	{
		printf("Failed to initialize!\n");
	}
	else
	{
		//Load media
		if (!loadMediaPNG(gPNGSurface,gScreenSurface))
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
					
				}

				//Apply the PNG image
				SDL_BlitSurface(gPNGSurface, NULL, gScreenSurface, NULL);

				//Update the surface
				SDL_UpdateWindowSurface(gWindow);
			}
		}
	}
	//Free resources and close SDL
	closePNG(gPNGSurface,gWindow);


	return 0;
}

