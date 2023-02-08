#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <SDL_mixer.h>

#include "../global.h"
#include <iostream>
#include <vector>

class LSounds {
public:
	enum Sounds{
		MUSIC1,
		//MUSIC2,
		MUSIC_MAX = MUSIC1,
		SCRATCH21,
		HIGH21,
		MEDIUM21,

		LOW21,
		CHUNK_MAX = LOW21,
		SOUNDS_MAX = LOW21
	};

	LSounds();

	//destructor, deallocate memory
	~LSounds();

	//free resources
	void free();

	//get path
	std::string getSoundPath(Sounds sound);

	bool loadMusicFromFile(Sounds sound);

	bool loadChunkFromFile(Sounds sound);

	//void handleKeyState(const Uint8*& state);

	int mapSoundtoState(int sound);
	
	//getter
	int getLoadedSound();

	Mix_Chunk* getChunk();

	Mix_Music* getMusic();

	void playMusic();

	void playChunk();

	static void clearCurrentMusic();


private:

	int loadedSound;
	Mix_Chunk* chunk;
	Mix_Music* music;

	static Mix_Music* currentMusic;
};
