//Using SDL and standard IO
#include "main.h"

SDL_Rect insideTextbox = { SCREEN_WIDTH / 10, SCREEN_HEIGHT / 2 - outlineWidth, SCREEN_WIDTH * 4 / 5, SCREEN_HEIGHT / 2 };
SDL_Rect outsideTextbox = { insideTextbox.x - outlineWidth, insideTextbox.y - outlineWidth, insideTextbox.w + outlineWidth * 2, insideTextbox.h + outlineWidth * 2 };

//The window renderer
SDL_Renderer* gRenderer = NULL;

LTexture gPromptTextTexture;
TTF_Font* gFont = NULL;

Enemy enemy;

void selectTexture(Actions action)
{
	switch (action)
	{
	case ENEMY_APPEARED:
		enemy = IDLE;
		return;
	case ENEMY_ATK:
		enemy = ATK;
		return;
	case ENEMY_COUNTER_POSTURE:
		enemy = COUNTER;
		return;
	case ENEMY_COUNTER:
		enemy = COUNTER;
		return;
	case ENEMY_IDLE:
		enemy = IDLE;
		return;
	case PLAYER_ATK:
		enemy = DMG;
		return;
	case PLAYER_DEFENSE:
	case WIN:
		enemy = DMG;
		return;
	default:
		return;
	}
}

void display(Actions action, Pon pon[], LText text[], int frame)
{
	frame /= 5;
	selectTexture(action);
	text[action].renderTextbox();
	text[action].renderText(frame);
	pon[enemy].render(frame / 12 % 4);
}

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
		if (!loadSounds(&sounds))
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

				for (int i = 0; i < LSounds::SOUNDS_MAX + 1; i++)
				{
					std::cout << sounds[i].getSoundPath(static_cast<LSounds::Sounds>(i)) << "\n";
				}
				//Main loop flag
				bool quit = false;

				//Event handler
				SDL_Event e;

				//敵の定義
				Pon pon[Enemy_MAX];
				pon[0].setTexture(&(textures[PON_L]));
				pon[1].setTexture(&(textures[ATK_L]));
pon[2].setTexture(&(textures[COUNTER_L]));
				pon[3].setTexture(&(textures[DMG_L]));
				//エフェクトの定義
				Effect effect;
				effect.loadFromFile("resources/effects/ef.png");
				//テキスト読み込み
				LText text[Actions_MAX];
				for (int i = 0; i < Actions_MAX; i++)
				{
					text[i].loadText(getText(static_cast<Actions>(i)), textColor);
				}
				//アンまかせた この配列にいれてくれ
				Actions action[] = {ENEMY_APPEARED, ENEMY_ATK, PLAYER_DEFENSE, ENEMY_IDLE, PLAYER_ATK, ENEMY_COUNTER_POSTURE, PLAYER_ACCUMULATE_STRENGTH, ENEMY_IDLE, PLAYER_ATK, WIN};
				int turn = 0;
				//While application is running
				while (!quit)
				{
					static int frame = 0;
					static int effect_frame = 0;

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
					}

					//Clear screen
					SDL_SetRenderDrawColor(gRenderer, 0x00, 0x00, 0x00, 0x00);
					SDL_RenderClear(gRenderer);

					//Render objects
					display(action[turn], pon, text, frame);
					if (action[turn] == PLAYER_ATK)
					{
						if (effect_frame < 4 * 120)
						{
							effect_frame++;
							SDL_Rect clip = { (effect.getWidth() / 5) * (effect_frame / 10), 0, effect.getWidth() / 5, effect.getHeight() };
							effect.render(SCREEN_WIDTH / 2 - effect.getWidth() / 3, 0, &clip);
						}
					} else {
						effect_frame = 0;
					}

					//Update screen
					SDL_RenderPresent(gRenderer);

					//Go to next frame
					++frame;
					if (frame > 150)
					{
						++turn;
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
	closeTextures(&textures, gRenderer, gWindow);

	return 0;
}

