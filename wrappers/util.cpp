#include "util.h"


bool init(LWindow& gWindow, SDL_Renderer*& gRenderer)
{
	//Initialization flag
	bool success = true;

	//Initialize SDL
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
		success = false;
	}
	else
	{
		//Set texture filtering to linear
		if (!SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"))
		{
			printf("Warning: Linear texture filtering not enabled!");
		}

		//Create window
		if (!gWindow.init())
		{
			printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
			success = false;
		}
		else
		{
			//Create renderer for window
			gRenderer = gWindow.createRenderer();
			if (gRenderer == NULL)
			{
				printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());
				success = false;
			}
			else
			{
				//Initialize renderer color
				SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);

				//Initialize PNG loading
				int imgFlags = IMG_INIT_PNG;
				if (!(IMG_Init(imgFlags) & imgFlags))
				{
					printf("SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError());
					success = false;
				}

				//Initialize SDL_mixer
				if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
				{
					printf("SDL_mixer could not initialize! SDL_mixer Error: %s\n", Mix_GetError());
					success = false;
				}

				#if defined(SDL_TTF_MAJOR_VERSION)
				//Initialize SDL_ttf
				if (TTF_Init() == -1)
				{
					printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
					success = false;
				}
				#endif		
			}
		}
	}

	return success;
}

bool init(SDL_Window*& gWindow, SDL_Surface*& gScreenSurface)
{
	//Initialization flag
	bool success = true;

	//Initialize SDL
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
		success = false;
	}
	else
	{
		//Create window
		gWindow = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
		if (gWindow == NULL)
		{
			printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
			success = false;
		}
		else
		{
			//Initialize PNG loading
			int imgFlags = IMG_INIT_PNG;
			if (!(IMG_Init(imgFlags) & imgFlags))
			{
				printf("SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError());
				success = false;
			}
			else
			{
				//Get window surface
				gScreenSurface = SDL_GetWindowSurface(gWindow);
			}
		}
	}

	return success;
}

bool init(SDL_Window*& gWindow, SDL_Renderer*& gRenderer)
{
	//Initialization flag
	bool success = true;

	//Initialize SDL
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
	{
		printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
		success = false;
	}
	else
	{
		//Set texture filtering to linear
		if (!SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"))
		{
			printf("Warning: Linear texture filtering not enabled!");
		}

		//Create window
		gWindow = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
		if (gWindow == NULL)
		{
			printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
			success = false;
		}
		else
		{
			//Create renderer for window
			gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
			if (gRenderer == NULL)
			{
				printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());
				success = false;
			}
			else
			{
				//Initialize renderer color
				SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);

				//Initialize PNG loading
				int imgFlags = IMG_INIT_PNG;
				if (!(IMG_Init(imgFlags) & imgFlags))
				{
					printf("SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError());
					success = false;
				}

				//Initialize SDL_mixer
				if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
				{
					printf("SDL_mixer could not initialize! SDL_mixer Error: %s\n", Mix_GetError());
					success = false;
				}

				#if defined(SDL_TTF_MAJOR_VERSION)
				//Initialize SDL_ttf
				if (TTF_Init() == -1)
				{
					printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
					success = false;
				}
				#endif		
			}
		}
	}

	return success;
}

std::string getTexturePath(Textures texture)
{
	switch (texture)
	{
		case FOO:
			return "resources/10/foo.png";

		case DOTS:
			return "resources/11/dots.png";

		case FADEIN:
			return "resources/13/fadein.png";

		case FADEOUT:
			return "resources/13/fadeout.png";

		case ANIMATION14:
			return "resources/14/foo.png";

		case ARROW:
			return "resources/15/arrow.png";

		case BUTTON17:
			return "resources/17/button.png";

		case PRESS18:
			return "resources/18/press.png";

		case DOWN18:
			return "resources/18/down.png"; 

		case LEFT18:
			return "resources/18/left.png"; 

		case RIGHT18:
			return "resources/18/right.png"; 

		case UP18:
			return "resources/18/up.png"; 

		case BACKGROUND:
			return "resources/10/background.png";

		case PROMPT21:
			return "resources/21/prompt.png";

		case DOT26:
			return "resources/26/dot.bmp";

		case WINDOW35:
			return "resources/35/window.png";

		case RAKKYO_L:
			return "resources/pon/rakkyo_l.png";

		case RAKKYO_M:
			return "resources/pon/rakkyo_m.png";

		case RAKKYO_R:
			return "resources/pon/rakkyo_r.png";

		case ATTACK_L:
			return "resources/pon/atk_l.png";

		case ATTACK_M:
			return "resources/pon/atk_m.png";

		case ATTACK_R:
			return "resources/pon/atk_r.png";

		case DAMAGED_L:
			return "resources/pon/dmg_l.png";

		case DAMAGED_M:
			return "resources/pon/dmg_m.png";

		case DAMAGED_R:
			return "resources/pon/dmg_r.png";

		case DEFEND_L:
			return "resources/pon/defend_l.png";

		case DEFEND_M:
			return "resources/pon/defend_m.png";

		case DEFEND_R:
			return "resources/pon/defend_r.png";

		default:
			std::cout << "FAIL";
			return "FAILURE!!";
	}
}

bool LoadTextures(std::vector<LTexture>* textures)
{

	//Loading success flag
	bool success = true;

	for(int i = 0; i < Textures_MAX + 1 ; i++)
	{
		textures->push_back(LTexture());
	}

	for (int texture = 0; texture < textures->size(); texture++)
	{
		//Load Foo' texture
		if (!((*textures)[texture].loadFromFile(getTexturePath(static_cast<Textures>(texture)))))
		{
			printf("Failed to load texture image %d!\n", texture);
			success = false;
		}

		if (texture >= RAKKYO_L) 
		{
			(*textures)[texture].setHeight(PON_WIDTH);
			(*textures)[texture].setWidth(PON_WIDTH);
		}
	}

	return success;
}

void freeTextures(std::vector<LTexture>* textures)
{
	for (int i = 0; i < Textures_MAX + 1; i++)
	{
		(*textures)[i].free();
	}

}

bool loadSounds(std::vector<LSounds>* sounds)
{
	//Loading success flag
	bool success = true;

	for (int i = 0; i < LSounds::SOUNDS_MAX + 1; i++)
	{
		sounds->push_back(LSounds());
	}

	//load musics
	for (int sound = 0;  sound< LSounds::MUSIC_MAX+1; sound++)
	{
		//Load music
		if (!((*sounds)[sound].loadMusicFromFile(static_cast<LSounds::Sounds>(sound))))
		{
			printf("Failed to load music ,id :%d!\n", sound);
			success = false;
		}
		else
		{
			std::cout << sound << "\n";
		}
	}

	//load chunk
	for (int sound = LSounds::MUSIC_MAX + 1; sound < LSounds::CHUNK_MAX + 1; sound++)
	{
		//Load 
		if (!((*sounds)[sound].loadChunkFromFile(static_cast<LSounds::Sounds>(sound))))
		{
			printf("Failed to load sound ,id :%d!\n", sound);
			success = false;
		}
		else
		{
			std::cout << sound << "\n";
		}
	}


	return success;
}


void freeSounds(std::vector<LSounds>* sounds)
{
	for (int i = 0; i < LSounds::SOUNDS_MAX + 1; i++)
	{
		(*sounds)[i].free();
	}
}

SDL_Surface* loadSurface(std::string path, SDL_Surface* const& gScreenSurface)
{
	//The final optimized image
	SDL_Surface* optimizedSurface = NULL;

	//Load image at specified path
	SDL_Surface* loadedSurface = NULL;
	SDL_RWops* io = SDL_RWFromFile(path.c_str(), "rb");
	loadedSurface = IMG_LoadPNG_RW(io);
	
	if (loadedSurface == NULL)
	{
		printf("Unable to load image %s! SDL_image Error: %s\n", path.c_str(), IMG_GetError());
	}
	else
	{
		//Convert surface to screen format
		optimizedSurface = SDL_ConvertSurface(loadedSurface, gScreenSurface->format, 0);
		if (optimizedSurface == NULL)
		{
			printf("Unable to optimize image %s! SDL Error: %s\n", path.c_str(), SDL_GetError());
		}


		//freeing this cause error
		SDL_FreeSurface(loadedSurface);
	}

	return optimizedSurface;
}


bool loadMediaPNG(SDL_Surface*& gPNGSurface, SDL_Surface* const& gScreenSurface)
{
	//Loading success flag
	bool success = true;

	//Load PNG surface
	gPNGSurface = loadSurface("resources/06/loaded.png", gScreenSurface);
	if (gPNGSurface == NULL)
	{
		printf("Failed to load PNG image!\n");
		success = false;
	}

	return success;
}

bool loadMediaTexture(SDL_Texture*& gTexture, SDL_Renderer* const& gRenderer)
{
	//Loading success flag
	bool success = true;

	//Load PNG texture
	gTexture = loadTexture("resources/07/texture.png", gRenderer);
	if (gTexture == NULL)
	{
		printf("Failed to load texture image!\n");
		success = false;
	}

	return success;
}

SDL_Texture* loadTexture(std::string path, SDL_Renderer* const& gRenderer)
{
	//The final texture
	SDL_Texture* newTexture = NULL;

	//Load image at specified path
	SDL_Surface* loadedSurface = IMG_Load(path.c_str());
	if (loadedSurface == NULL)
	{
		printf("Unable to load image %s! SDL_image Error: %s\n", path.c_str(), IMG_GetError());
	}
	else
	{
		//Create texture from surface pixels
		newTexture = SDL_CreateTextureFromSurface(gRenderer, loadedSurface);
		if (newTexture == NULL)
		{
			printf("Unable to create texture from %s! SDL Error: %s\n", path.c_str(), SDL_GetError());
		}

		//Get rid of old loaded surface
		SDL_FreeSurface(loadedSurface);
	}

	return newTexture;
}

void close( SDL_Window*& gWindow)
{
	//Destroy window
	SDL_DestroyWindow(gWindow);
	gWindow = NULL;

	//Quit SDL subsystems
	IMG_Quit();
	SDL_Quit();
}

void close(SDL_Renderer*& gRenderer, SDL_Window*& gWindow)
{
	//Destroy window	
	SDL_DestroyRenderer(gRenderer);
	SDL_DestroyWindow(gWindow);
	gWindow = NULL;
	gRenderer = NULL;

	//Quit SDL subsystems
	IMG_Quit();
	SDL_Quit();
}

void closePNG(SDL_Surface*& gPNGSurface, SDL_Window*& gWindow)
{
	//Free loaded image
	SDL_FreeSurface(gPNGSurface);
	gPNGSurface = NULL;

	close(gWindow);

}

void closeTexture(SDL_Texture*& gTexture,SDL_Renderer*& gRenderer, SDL_Window*& gWindow)
{
	//Free loaded image
	SDL_DestroyTexture(gTexture);
	gTexture = NULL;

	close(gRenderer, gWindow);
}


void closeTextures(std::vector<LTexture>* textures, SDL_Renderer*& gRenderer, LWindow& gWindow)
{
	//Free loaded image
	freeTextures(textures);

	//Destroy window    
	SDL_DestroyRenderer(gRenderer);
	gWindow.free();
}

void closeTextures(std::vector<LTexture>* textures, SDL_Renderer*& gRenderer, SDL_Window*& gWindow)
{
	freeTextures(textures);
	close(gRenderer, gWindow);
}



#if defined(SDL_TTF_MAJOR_VERSION)
bool loadMediaTTF(LTexture* texture)
{
	//Loading success flag
	bool success = true;

	//Open the font
	gFont = TTF_OpenFont("resources/16/lazy.ttf", 28);
	if (gFont == NULL)
	{
		printf("Failed to load lazy font! SDL_ttf Error: %s\n", TTF_GetError());
		success = false;
	}
	else
	{
		//Render text
		SDL_Color textColor = { 0, 0, 0 };
		if (!texture->loadFromRenderedText("ORE GA GANDAMU", textColor))
		{
			printf("Failed to render text texture!\n");
			success = false;
		}
	}

	return success;
}



void closeTTF(LTexture* texture, SDL_Renderer*& gRenderer, SDL_Window*& gWindow)
{
	//Free loaded images
	texture->free();

	//Free global font
	TTF_CloseFont(gFont);
	gFont = NULL;

	//Destroy window    
	SDL_DestroyRenderer(gRenderer);
	SDL_DestroyWindow(gWindow);
	gWindow = NULL;
	gRenderer = NULL;

	//Quit SDL subsystems
	TTF_Quit();
	IMG_Quit();
	SDL_Quit();
}

char* getFontPath()
{
	return "resources/font/k8x12.ttf";
}

Text parseEnemyAction(std::string action)
{
	if (action == "ATTACK")
	{
		return ENEMY_OFFENSIVE_POSTURE;
	}
	else if (action == "IDLE")
	{
		return ENEMY_IDLE_POSTURE;
	}
	else if (action == "DEFEND")
	{
		return ENEMY_DEFENSIVE_POSTURE;
	}
	else if (action == "DEAD")
	{
		return ENEMY_DEAD;
	}
}

Text parsePlayerAction(std::string action)
{
	if (action == "ATTACKED")
	{
		return PLAYER_ATTACK;
	}
	else if (action == "DEFENDED")
	{
		return PLAYER_DEFEND;
	}
	else if (action == "IDLE")
	{
		return PLAYER_IDLE;
	}
	else if (action == "DEAD")
	{
		return PLAYER_DEAD;
	}
	else if (action == "COUNTER_DEAD")
	{
		return PLAYER_COUNTER_DEAD;
	}
	else if (action == "CLEAR")
	{
		return PLAYER_VICTORY;
	}
}

Text parseTurnOutcome(Text enemyAction, Text playerAction)
{
	switch (enemyAction)
	{
		case ENEMY_OFFENSIVE_POSTURE:
			if (playerAction == PLAYER_DEFEND)
			{
				return PLAYER_DEFEND_SUCCESS;
			}
			else
			{
				return GAME_OVER;
			}
			break;
		case ENEMY_DEFENSIVE_POSTURE:
			if (playerAction == PLAYER_COUNTER_DEAD)
			{
				return GAME_OVER;
				break;
			}
			else return IDLE_TURN;
			break;
		case ENEMY_IDLE_POSTURE:
			if (playerAction == PLAYER_ATTACK)
			{
				return PLAYER_ATTACK_SUCCESS;
			}
			else return IDLE_TURN;
			break;
		case ENEMY_DEAD:
			return STAGE_CLEAR;
	}
}

char* getText(Text text)
{
	switch (text)
	{
	case ENEMY_APPEARED:
		return u8"ポン が あらわれた！";

	case ENEMY_OFFENSIVE_POSTURE:
		return u8"ポン は こうげき の しせい を とっている！";

	case ENEMY_IDLE_POSTURE:
		return u8"ポン は つかれた ようだ";
	
	case ENEMY_DEFENSIVE_POSTURE:
		return u8"ポン は ぼうぎょ の かまえ を とっている";

	case ENEMY_DEAD:
		return u8"ポン を たおした！";



	case PLAYER_ATTACK:
		return u8"あなた は こうげき の しせい を とっている";

	case PLAYER_DEFEND:
		return u8"あなた は ぼうぎょ の かまえ を とっている";

	case PLAYER_IDLE:
		return u8"あなた は なにも しなかった...";

	case PLAYER_DEAD:
		return u8"あなた は　ポン に たおされた...";

	case PLAYER_COUNTER_DEAD:
		return u8"あなた の こうげき は ポン に カウンターされた！";

	case PLAYER_VICTORY:
		return u8"あなた　は　ポン　を　たおした！";

	case PLAYER_ATTACK_SUCCESS:
		return u8"ポン　は　ダメージ　を　うけった";

	case PLAYER_DEFEND_SUCCESS:
		return u8"あなた　は　こうげき　から　み　を　まもった";

	case PLAYER_ATTACK_FAIL:
		return u8"ポン　は　こうげき　から　み　を　まもった";

	case IDLE_TURN:
		return u8"なにもおこらなかった...";

	case GAME_OVER:
		return u8"ゲームオーバ！\nEscキーを押して終了";

	case STAGE_CLEAR:
		return u8"ステージクリア！\nEscキーを押して終了";

	default:
		return "error";
	}
}
#endif
