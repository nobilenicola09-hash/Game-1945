#include "AudioManager.h"
#include <stddef.h>

bool AudioManager_Init(AudioManager *audio, const char *bgPath, const char *enemyExpPath, const char *playerExpPath)
{
    if (audio == NULL) return false;

    *audio = (AudioManager){0};
    InitAudioDevice();
    if (!IsAudioDeviceReady())
    {
        return false;
    }

    audio->bgMusic = LoadMusicStream(bgPath);
    audio->bgMusic.looping = true;

    audio->enemyExplosion = LoadSound(enemyExpPath);
    audio->playerExplosion = LoadSound(playerExpPath);

    audio->initialized = true;
    AudioManager_SetVolumes(audio, 0.4f, 0.8f);

    if (audio->bgMusic.stream.buffer != NULL)
    {
        PlayMusicStream(audio->bgMusic);
    }

    return true;
}

void AudioManager_Update(AudioManager *audio)
{
    if (audio == NULL || !audio->initialized) return;

    if (audio->bgMusic.stream.buffer != NULL)
    {
        UpdateMusicStream(audio->bgMusic);
    }
}

void AudioManager_PlayEnemyExplosion(AudioManager *audio)
{
    if (audio == NULL || !audio->initialized) return;
    if (audio->enemyExplosion.frameCount > 0)
    {
        PlaySound(audio->enemyExplosion);
    }
}

void AudioManager_PlayPlayerExplosion(AudioManager *audio)
{
    if (audio == NULL || !audio->initialized) return;
    if (audio->playerExplosion.frameCount > 0)
    {
        PlaySound(audio->playerExplosion);
    }
}

void AudioManager_SetVolumes(AudioManager *audio, float bgVolume, float sfxVolume)
{
    if (audio == NULL || !audio->initialized) return;

    if (audio->bgMusic.stream.buffer != NULL)
    {
        SetMusicVolume(audio->bgMusic, bgVolume);
    }
    if (audio->enemyExplosion.frameCount > 0)
    {
        SetSoundVolume(audio->enemyExplosion, sfxVolume);
    }
    if (audio->playerExplosion.frameCount > 0)
    {
        SetSoundVolume(audio->playerExplosion, sfxVolume);
    }
}

void AudioManager_StopMusic(AudioManager *audio)
{
    if (audio == NULL || !audio->initialized) return;

    if (audio->bgMusic.stream.buffer != NULL)
    {
        StopMusicStream(audio->bgMusic);
    }
}


void AudioManager_RestartMusic(AudioManager *audio)
{
    if (audio == NULL || !audio->initialized) return;

    if (audio->bgMusic.stream.buffer != NULL)
    {
        StopMusicStream(audio->bgMusic);
        PlayMusicStream(audio->bgMusic);
    }
}

void AudioManager_Unload(AudioManager *audio)
{
    if (audio == NULL || !audio->initialized) return;

    if (audio->bgMusic.stream.buffer != NULL)
    {
        StopMusicStream(audio->bgMusic);
        UnloadMusicStream(audio->bgMusic);
    }
    if (audio->enemyExplosion.frameCount > 0)
    {
        UnloadSound(audio->enemyExplosion);
    }
    if (audio->playerExplosion.frameCount > 0)
    {
        UnloadSound(audio->playerExplosion);
    }



    
    CloseAudioDevice();
    audio->initialized = false;
}