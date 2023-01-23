//Using SDL and standard IO
#include "main.h"

SDL_Rect insideTextbox = { SCREEN_WIDTH / 10, SCREEN_HEIGHT / 2 - outlineWidth, SCREEN_WIDTH * 4 / 5, SCREEN_HEIGHT / 2 };
SDL_Rect outsideTextbox = { insideTextbox.x - outlineWidth, insideTextbox.y - outlineWidth, insideTextbox.w + outlineWidth * 2, insideTextbox.h + outlineWidth * 2 };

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
			gFont = TTF_OpenFont(getFontPath(), fontSize);
			if (gFont == NULL)
			{
				printf("Failed to load lazy font! SDL_ttf Error: %s\n", TTF_GetError());
			}
			else
			{
				//Set text color as black
				SDL_Color textColor = { 255, 255, 255, 255 };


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
				Pon pon;
				pon.setTexture(&(textures[RAKKYO_L]));

				//ゲーム内のテキスト
				LText text;
				text.loadText(getText(ENEMY_APPEARED), textColor);
				
				/*
				//テスト用
				bool textFlag = false;
				static int textFrame = 0;
				*/

				//While application is running
				while (!quit)
				{
					static int frame = 0;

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
						pon.handleEvent(e);
						
						/*
						//テスト用
						if (e.type == SDL_KEYDOWN) {
							if (e.key.keysym.sym == SDLK_e) {
								textFlag = true;
							}
						}
						*/
					}

					//Move the dot
					pon.move();

					//Clear screen
					SDL_SetRenderDrawColor(gRenderer, 0x00, 0x00, 0x00, 0x00);
					SDL_RenderClear(gRenderer);

					//Render objects
					pon.render(frame/6);

					
					//テスト用
					text.renderTextbox();
					static bool textFlag = true;
					static int textFrame = 0;
					text.renderText(textFrame / 6);

					if (textFlag) {
						textFrame++;
						if (textFrame/6 * fontSize > text.getWidth())
						{
							textFrame = text.getWidth();
							textFlag = false;
						}
					}
					

					//Update screen
					SDL_RenderPresent(gRenderer);

					//Go to next frame
					++frame;

					//Cycle animation
					if (frame / 6 >= 3)
					{
						frame = 0;
					}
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

