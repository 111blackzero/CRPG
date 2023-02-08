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

				//Main loop flag
				bool quit = false;

				//Event handler
				SDL_Event e;

				//The dot that will be moving around on the screen
				Pon pon;
				pon.setTexture(&(textures[RAKKYO_L]));
				//sounds[LSounds::HIGH21].playChunk();
				//ゲーム内のテキスト
				LText text;
				text.loadText(getText(ENEMY_APPEARED), textColor);
				//In memory text stream
				std::stringstream HPText;
				LTexture HP;

				HPText.str("");
				HPText << "Enemy HP: " << 5;
				const std::string& HPtmp = HPText.str();
				const char* HPcstr = HPtmp.c_str();
				if (!HP.loadFromRenderedText(HPcstr, textColor))
				{
					printf("Unable to render hp texture!\n");
				}
				
				//エフェクトの定義
				Effect effect;
				effect.loadFromFile("resources/effect/ef.png");

				constexpr int32_t FPS = 60;
				int32_t tickInteval = 1000 / FPS; // frequency in Hz to period in ms
				uint32_t lastUpdateTime = 0;
				int32_t deltaTime = 0;


				bool nextDial = false;
				int textFrame = 0;


				bool flashEnd = false;
				//While application is running
				while (!quit)
				{
					static int frame = 0;

					uint32_t currentTime = SDL_GetTicks();
					deltaTime = currentTime - lastUpdateTime;

					int32_t timeToSleep = tickInteval - deltaTime;
					if (timeToSleep > 0)
					{
						SDL_Delay(timeToSleep); // energy saving
					}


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
					static bool start = false;


					constexpr int MAX_DIAL = 3;
					if (nextDial == true && !gameEnd && start )
					{
						currentDial++;
						textFrame = 0;
						if (currentDial > MAX_DIAL) { currentDial = 1; currentTurn++; };
						if (currentTurn > content.size()) { currentTurn = content.size(); currentDial = MAX_DIAL; gameEnd = true; textFrame = text.getWidth(); };
						nextDial = false;
						if (currentDial == 3) { flashEnd = false; }
						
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
						else if(enemyAction == ENEMY_DEFENSIVE_POSTURE)
						{
							pon.setTexture(&(textures[DEFEND_L]));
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

					constexpr int FRAME_COEFF = 30;
					pon.render(frame/ FRAME_COEFF);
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

					if (turnOutcome == PLAYER_ATTACK_SUCCESS)
					{

						//Render red filled quad
						SDL_Rect fillRect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
						static int32_t flashFrame = 0;
						if (!flashEnd)
						{
							if (flashFrame % 9 ==0 || flashFrame % 9 == 1|| flashFrame % 9 == 2)
							{
								SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_BLEND);
								SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
							}
							else
							{

								SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0x00);
							}
							flashFrame++;

							if (flashFrame == 50)
							{
								flashFrame = 0;
								flashEnd = true;

								SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0x00);
							}
						}
						SDL_RenderFillRect(gRenderer, &fillRect);
					}

					
					//テスト用
					text.renderTextbox();
					static bool textFlag = true;
					if (textFrame == 0) { textFlag = true; };
					text.renderText(textFrame / 6);

					if (textFlag) {
						textFrame++;
						if (textFrame/6 * fontSize > text.getWidth())
						{
							textFrame = text.getWidth();
							textFlag = false;
						}
					}

					if (!start)
					{
						textures[STARTMENU].setHeight(SCREEN_HEIGHT);
						textures[STARTMENU].setWidth(SCREEN_WIDTH);
						textures[STARTMENU].render(0, 0);

						if (nextDial == true)
						{
							start = true;
							nextDial = false;
							textFrame = 0;
						}

						//Render red filled quad
						SDL_Rect playRect = { 50, SCREEN_HEIGHT/2, SCREEN_WIDTH-100, SCREEN_HEIGHT/2-50 };
						static bool playDir = 0;
						static uint8_t playAlpha = 0xFF;
						SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_BLEND);
						SDL_SetRenderDrawColor(gRenderer, 0x00, 0x00, 0x00, playAlpha);
						if (playDir == 0)
						{
							playAlpha=playAlpha-3;
							if (playAlpha <=2) { playDir = 1; }
						}
						else if (playDir == 1)
						{
							playAlpha=playAlpha+3;
							if (playAlpha >= 0xFD) { playDir = 0; }
						}

						SDL_RenderFillRect(gRenderer, &playRect);


					}
					

					//Update screen
					SDL_RenderPresent(gRenderer);

					//Go to next frame
					++frame;

					//Cycle animation
					if (frame/FRAME_COEFF >= 4)
					{
						frame = 0;
					}

					lastUpdateTime = currentTime;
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

