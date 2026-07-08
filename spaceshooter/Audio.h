#pragma once
#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"

// ---------- Audio asset paths ----------
// Using the exact uploaded filenames so nothing needs renaming on your end.
// Place both files in the "assets" folder next to the executable.
const char* BULLET_SOUND_PATH = "assets/driken5482-retro-laser-1-236669.mp3";
const char* BACKGROUND_MUSIC_PATH = "assets/freesound_community-epic-game-music-by-kris-klavenes-3-mins-49771.mp3";

Sound bulletFireSound;
Music backgroundMusic;

// Loads all audio. Call once after InitAudioDevice().
void InitAudio()
{
    bulletFireSound = LoadSound(BULLET_SOUND_PATH);
    backgroundMusic = LoadMusicStream(BACKGROUND_MUSIC_PATH);
    backgroundMusic.looping = true;
    PlayMusicStream(backgroundMusic);
}

// Call once per frame (regardless of game state) so the music keeps streaming.
void UpdateAudio()
{
    UpdateMusicStream(backgroundMusic);
}

// Plays the laser/bullet sound effect. Call every time a bullet is fired.
void PlayBulletSound()
{
    PlaySound(bulletFireSound);
}

// Frees audio resources. Call once before CloseWindow().
void UnloadAudio()
{
    UnloadSound(bulletFireSound);
    UnloadMusicStream(backgroundMusic);
}

#endif#pragma once
