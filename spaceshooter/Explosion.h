#pragma once
#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "raylib.h"

// ---------- Explosion settings ----------
// The explosion.png file is a strip of 6 frames placed side by side,
// each frame showing the blast a bit bigger than the last.
const int MAX_EXPLOSIONS = 10;
const int EXPLOSION_FRAME_COUNT = 6;
const int EXPLOSION_SIZE = 70;          // how big to draw each blast on screen
const float EXPLOSION_FRAME_TIME = 0.05f; // seconds each frame stays on screen

// ---------- Explosion state (parallel arrays, no structs) ----------
float explosionX[MAX_EXPLOSIONS];
float explosionY[MAX_EXPLOSIONS];
bool explosionActive[MAX_EXPLOSIONS];
int explosionFrame[MAX_EXPLOSIONS];
float explosionTimer[MAX_EXPLOSIONS];

Texture2D explosionTexture;
int explosionFrameWidth; // width of a single frame inside the sprite sheet

// Loads the explosion sprite sheet and marks every slot as inactive.
// Call this once, after InitWindow().
void InitExplosions()
{
    explosionTexture = LoadTexture("assets/explosion.png");
    explosionFrameWidth = explosionTexture.width / EXPLOSION_FRAME_COUNT;

    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        explosionActive[i] = false;
    }
}

// Starts a new explosion centered at (x, y), e.g. where an enemy was hit.
void SpawnExplosion(float x, float y)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        if (!explosionActive[i])
        {
            explosionActive[i] = true;
            explosionFrame[i] = 0;
            explosionTimer[i] = 0.0f;
            explosionX[i] = x - (EXPLOSION_SIZE / 2);
            explosionY[i] = y - (EXPLOSION_SIZE / 2);
            break; // only start one explosion per call
        }
    }
}

// Advances each active explosion to its next frame over time,
// and deactivates it once the last frame has played.
void UpdateExplosions()
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        if (explosionActive[i])
        {
            explosionTimer[i] += GetFrameTime();

            if (explosionTimer[i] >= EXPLOSION_FRAME_TIME)
            {
                explosionTimer[i] = 0.0f;
                explosionFrame[i]++;

                if (explosionFrame[i] >= EXPLOSION_FRAME_COUNT)
                {
                    explosionActive[i] = false;
                }
            }
        }
    }
}

// Draws every active explosion at its current frame.
void DrawExplosions()
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        if (explosionActive[i])
        {
            // Pick out just the current frame's slice from the sprite sheet
            Rectangle source = { (float)(explosionFrame[i] * explosionFrameWidth), 0,
                                  (float)explosionFrameWidth, (float)explosionTexture.height };
            Rectangle dest = { explosionX[i], explosionY[i], (float)EXPLOSION_SIZE, (float)EXPLOSION_SIZE };
            Vector2 origin = { 0, 0 };

            DrawTexturePro(explosionTexture, source, dest, origin, 0.0f, WHITE);
        }
    }
}

// Frees the explosion texture. Call this once before CloseWindow().
void UnloadExplosions()
{
    UnloadTexture(explosionTexture);
}

#endif