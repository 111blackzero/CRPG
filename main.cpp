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
	system("notepad.exe ./tcc/user.c");
	system("compile.bat");
	std::vector<std::vector<std::string>> content = loadCSV("./tcc/output.txt");
	dumpCSV(content);
	//std::cout << content[0][0]<<"\n";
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
				//In memory text stream
				std::stringstream HPText;
				LTexture HP;

				HPText.str("");
				HPText << "Enemy HP: " << 10;
				const std::string& HPtmp = HPText.str();
				const char* HPcstr = HPtmp.c_str();
				if (!HP.loadFromRenderedText(HPcstr, textColor))
				{
					printf("Unable to render hp texture!\n");
				}
				
				//エフェクトの定義
				Effect effect;
				effect.loadFromFile("resources/effect/ef.png");

				//While application is running
				while (!quit)
				{
					static int frame = 0;
					bool nextDial = false;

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


						//next dialogue
						if (e.type == SDL_KEYDOWN) {
							if (e.key.keysym.sym == SDLK_SPACE) {
								nextDial = true;
							}

							if (e.key.keysym.sym == SDLK_ESCAPE)
							{
								quit = true;
							}
						}

					}

					//update game logic
					static int currentTurn = 1;
					static int currentDial = 1;
					static bool gameEnd = false;
					constexpr int MAX_DIAL = 3;
					if (nextDial == true && !gameEnd )
					{
						currentDial++;
						if (currentDial > MAX_DIAL) { currentDial = 1; currentTurn++; };
						if (currentTurn > content.size()) { currentTurn = content.size(); currentDial = MAX_DIAL; gameEnd = true; };
					}
					
					
					static Text enemyAction = ENEMY_APPEARED; 
					static Text playerAction = PLAYER_VICTORY;
					//update enemy action
					if (currentDial == 1)
					{
						enemyAction = parseEnemyAction(content[(currentTurn - 1)][0]);
						//update animation
						if (enemyAction == ENEMY_OFFENSIVE_POSTURE)
						{
							pon.setTexture(&(textures[ATTACK_L]));
						}
						else if (enemyAction == ENEMY_DEAD)
						{
							pon.setTexture(&(textures[DAMAGED_L]));
						}
						else 
						{
							pon.setTexture(&(textures[RAKKYO_L]));
						}

						//update dialogue
						text.loadText( getText( enemyAction) , textColor);

					}

					//update player action
					if (currentDial == 2)
					{
						playerAction = parsePlayerAction(content[(currentTurn - 1)][1]);
						//update dialogue
						text.loadText(getText(playerAction), textColor);



					}

					static Text turnOutcome = IDLE_TURN;
					//turn outcome
					if (currentDial == 3)
					{ 
						turnOutcome = parseTurnOutcome(enemyAction, playerAction);
						//update animation
						if (turnOutcome == PLAYER_ATTACK_SUCCESS ||
							turnOutcome == PLAYER_DEFEND_SUCCESS ||
							turnOutcome == STAGE_CLEAR)
						{
							pon.setTexture(&(textures[DAMAGED_L]));
						}
						else
						{
							pon.setTexture(&(textures[RAKKYO_L]));
						}

						
						//update dialogue
						text.loadText(getText(turnOutcome), textColor);

						// update HP
						HPText.str("");
						HPText << "Enemy HP: " << content[(currentTurn - 1)][2];
						const std::string& HPtmp = HPText.str();
						const char* HPcstr = HPtmp.c_str();
						if (!HP.loadFromRenderedText(HPcstr, textColor))
						{
							printf("Unable to render hp texture!\n");
						}
					}

					//Clear screen
					SDL_SetRenderDrawColor(gRenderer, 0x00, 0x00, 0x00, 0x00);
					SDL_RenderClear(gRenderer);

					//Render objects
					pon.render(frame/40);
					HP.render(0, 0);


					static int effect_frame = 0;
					if (playerAction == PLAYER_ATTACK)
					{
						if (effect_frame < 4 * 120)
						{
							effect_frame++;
							SDL_Rect effectClip = { (effect.getWidth() / 5) * (effect_frame / 10), 0, effect.getWidth() / 5, effect.getHeight() };
							effect.render(SCREEN_WIDTH / 2 - effect.getWidth() / 3, 0, &effectClip);
						}
					}
					else {
						effect_frame = 0;
					}


					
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
					if (frame / 40 >= 4)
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

