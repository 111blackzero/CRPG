#include "sounds.h"


Mix_Music* LSounds::currentMusic;

LSounds::LSounds() :
	chunk(NULL), music(NULL), loadedSound(-1)
{
	//initialize
	currentMusic = NULL;
}

LSounds::~LSounds()
{
	free();
}

void LSounds::free()
{
	if (chunk != NULL)
	{
		Mix_FreeChunk(chunk);
		chunk = NULL;
	}

	if (music != NULL)
	{
		Mix_FreeMusic(music);
		music = NULL;
	}
}

std::string LSounds::getSoundPath(Sounds sound)
{
	switch (sound)
	{
		case MUSIC21:
			return "resources/21/beat.wav";

		case SCRATCH21:
			return "resources/21/scratch.wav";

		case HIGH21:
			return "resources/21/high.wav";

		case MEDIUM21:
			return "resources/21/medium.wav";

		case LOW21:
			return "resources/21/low.wav";

		default:
			std::cout << "Fail to load sound path";
			return "FAILLL";
	}
}

bool LSounds::loadMusicFromFile(Sounds sound)
{
	free();
	bool success = true;

	//Load music
	music = Mix_LoadMUS(getSoundPath(sound).c_str());
	if (music == NULL)
	{
		printf("Failed to load music! SDL_mixer Error: %s\n", Mix_GetError());
		success = false;
	}

	loadedSound = sound;
	return success;
}

bool LSounds::loadChunkFromFile(Sounds sound)
{
	free();
	bool success = true;

	//Load music
	chunk = Mix_LoadWAV(getSoundPath(sound).c_str());
	if (chunk == NULL)
	{
		printf("Failed to load effect! SDL_mixer Error: %s\n", Mix_GetError());
		success = false;
	}

	loadedSound = sound;
	return success;
}

void LSounds::handleKeyState(const Uint8*& state)
{
	if (music == NULL && chunk == NULL)
	{
		std::cout << "No loaded sound!\n";
		return;
	}


	//handle effect

	int soundKeyState = mapSoundtoState(loadedSound);

	//key doesnt correspond to state
	if (soundKeyState == -1)
	{
		//do nothing
		return;
	}

	if (chunk!=NULL && state[soundKeyState] ==1)
	{
		Mix_PlayChannel(-1, chunk, 0);
	}
	
}

void LSounds::playMusic()
{
	//handle music
	if (music != NULL)
	{
		//If there is no music playing or other music is played
		if (music != currentMusic || Mix_PlayingMusic() == 0)
		{
			//Play the music
			Mix_PlayMusic(music, -1);
			currentMusic = music;
		}
		//If music is being played
		else if (currentMusic == music)
		{
			//If the music is paused
			if (Mix_PausedMusic() == 1)
			{
				//Resume the music
				Mix_ResumeMusic();
			}
			//If the music is playing
			else
			{
				//Pause the music
				Mix_PauseMusic();
			}
		}
	}
}

int LSounds::mapSoundtoState(int sound)
{
	switch (sound)
	{
	case MUSIC21:
		return SDL_SCANCODE_9;

	case SCRATCH21:
		return SDL_SCANCODE_4;

	case HIGH21:
		return SDL_SCANCODE_1;

	case MEDIUM21:
		return SDL_SCANCODE_2;

	case LOW21:
		return SDL_SCANCODE_3;

	default:
		return -1;
	}
}

void LSounds::clearCurrentMusic()
{
	currentMusic = NULL;
}

int LSounds::getLoadedSound() 
{
	return loadedSound;
}

Mix_Chunk* LSounds::getChunk()
{
	return chunk;
}

Mix_Music* LSounds::getMusic()
{
	return music;
}