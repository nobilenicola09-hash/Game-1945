#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include "raylib.h"
#include <stdbool.h>

typedef struct AudioManager
{
    Music bgMusic;
    Sound enemyExplosion;
    Sound playerExplosion;
    bool initialized;
} AudioManager;

bool AudioManager_Init(AudioManager *audio, const char *bgPath, const char *enemyExpPath, const char *playerExpPath);
void AudioManager_Update(AudioManager *audio);
void AudioManager_PlayEnemyExplosion(AudioManager *audio);
void AudioManager_PlayPlayerExplosion(AudioManager *audio);
void AudioManager_SetVolumes(AudioManager *audio, float bgVolume, float sfxVolume);
void AudioManager_Unload(AudioManager *audio);
void AudioManager_StopMusic(AudioManager *audio);
void AudioManager_RestartMusic(AudioManager *audio);

#endif //AUDIO_MANAGER_H