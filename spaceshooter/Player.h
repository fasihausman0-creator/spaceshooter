#pragma once
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "Audio.h"

// ---------- Player settings (named constants, no magic numbers) ----------
const int PLAYER_WIDTH = 60;
const int PLAYER_HEIGHT = 60;
const float PLAYER_SPEED = 6.0f;
const int PLAYER_MAX_LIVES = 3;

// ---------- Bullet settings ----------
// Raised from the original 10 since H/J now fire multiple bullets per press.
const int MAX_BULLETS = 30;
const int BULLET_WIDTH = 14;
const int BULLET_HEIGHT = 24;
const float BULLET_SPEED = 9.0f;
const float BULLET_SPREAD_GAP = 18.0f; // horizontal gap between bullets in a burst

// ---------- Player state (plain global variables, no structs) ----------
float playerX;
float playerY;
Texture2D playerTexture;

// Brief flicker + invulnerability window after taking a hit, so one
// collision can't drain all 3 lives in a single frame.
bool playerHit = false;
float playerHitTimer = 0.0f;
const float PLAYER_HIT_FLASH_TIME = 1.0f;

// ---------- Bullet state (parallel arrays, matches original plan) ----------
float bulletX[MAX_BULLETS];
float bulletY[MAX_BULLETS];
bool bulletActive[MAX_BULLETS];
Texture2D bulletTexture;

// Loads the player image and sets the starting position.
// Call this once, after InitWindow().
void InitPlayer(int screenWidth, int screenHeight)
{
    playerTexture = LoadTexture("assets/player_ship.png");
    bulletTexture = LoadTexture("assets/bullet.png");

    playerX = (float)((screenWidth / 2) - (PLAYER_WIDTH / 2));
    playerY = (float)(screenHeight - PLAYER_HEIGHT - 20);
    playerHit = false;
    playerHitTimer = 0.0f;

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        bulletActive[i] = false;
    }
}

// Resets position/hit-state/bullets for a new level. Textures stay loaded.
void ResetPlayerForLevel(int screenWidth, int screenHeight)
{
    playerX = (float)((screenWidth / 2) - (PLAYER_WIDTH / 2));
    playerY = (float)(screenHeight - PLAYER_HEIGHT - 20);
    playerHit = false;
    playerHitTimer = 0.0f;

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        bulletActive[i] = false;
    }
}

// Reads input and moves the ship, keeping it inside the play area,
// and counts down the post-hit flicker/invulnerability timer.
void UpdatePlayer(int screenWidth)
{
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
    {
        playerX -= PLAYER_SPEED;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    {
        playerX += PLAYER_SPEED;
    }

    if (playerX < 0)
    {
        playerX = 0;
    }
    if (playerX > screenWidth - PLAYER_WIDTH)
    {
        playerX = (float)(screenWidth - PLAYER_WIDTH);
    }

    if (playerHitTimer > 0.0f)
    {
        playerHitTimer -= GetFrameTime();
        if (playerHitTimer <= 0.0f)
        {
            playerHitTimer = 0.0f;
            playerHit = false;
        }
    }
}

// Fires one bullet straight up the middle. Used by the SPACE key.
void FireBullet()
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bulletActive[i])
        {
            bulletActive[i] = true;
            bulletX[i] = playerX + (PLAYER_WIDTH / 2) - (BULLET_WIDTH / 2);
            bulletY[i] = playerY;
            PlayBulletSound();
            break; // only fire one bullet per press
        }
    }
}

// Fires "count" bullets in an evenly spaced burst, centered on the ship.
// Used by the H key (3 bullets) and J key (2 bullets).
void FireBulletBurst(int count)
{
    float startOffset = -((count - 1) * BULLET_SPREAD_GAP) / 2.0f;
    int fired = 0;

    for (int i = 0; i < MAX_BULLETS && fired < count; i++)
    {
        if (!bulletActive[i])
        {
            bulletActive[i] = true;
            bulletX[i] = playerX + (PLAYER_WIDTH / 2) - (BULLET_WIDTH / 2) + startOffset + (fired * BULLET_SPREAD_GAP);
            bulletY[i] = playerY;
            fired++;
        }
    }

    if (fired > 0)
    {
        PlayBulletSound();
    }
}

// Moves all active bullets upward and deactivates any that leave the screen.
void UpdateBullets()
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (bulletActive[i])
        {
            bulletY[i] -= BULLET_SPEED;

            if (bulletY[i] + BULLET_HEIGHT < 0)
            {
                bulletActive[i] = false;
            }
        }
    }
}

// Draws all active bullets using the glowing blue bullet image.
void DrawBullets()
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (bulletActive[i])
        {
            Rectangle source = { 0, 0, (float)bulletTexture.width, (float)bulletTexture.height };
            Rectangle dest = { bulletX[i], bulletY[i], (float)BULLET_WIDTH, (float)BULLET_HEIGHT };
            Vector2 origin = { 0, 0 };

            DrawTexturePro(bulletTexture, source, dest, origin, 0.0f, WHITE);
        }
    }
}

// Draws the player ship, flickering (skipping every other frame) while
// the post-hit invulnerability window is active.
void DrawPlayer()
{
    bool shouldDraw = true;
    if (playerHit)
    {
        int blinkPhase = (int)(playerHitTimer * 10.0f) % 2;
        shouldDraw = (blinkPhase == 0);
    }

    if (shouldDraw)
    {
        Rectangle source = { 0, 0, (float)playerTexture.width, (float)playerTexture.height };
        Rectangle dest = { playerX, playerY, (float)PLAYER_WIDTH, (float)PLAYER_HEIGHT };
        Vector2 origin = { 0, 0 };

        DrawTexturePro(playerTexture, source, dest, origin, 0.0f, WHITE);
    }
}

// Rectangle-overlap test between the player ship and an arbitrary box
// (used for enemy bullets and enemy ships touching the player).
// Returns false while the post-hit invulnerability window is active.
bool CheckPlayerHit(float x, float y, int width, int height)
{
    if (playerHit) return false;

    bool overlapX = (x < playerX + PLAYER_WIDTH) && (x + width > playerX);
    bool overlapY = (y < playerY + PLAYER_HEIGHT) && (y + height > playerY);
    return overlapX && overlapY;
}

// Call this once when something damages the player.
// Starts the brief flicker/invulnerability window.
void RegisterPlayerHit()
{
    playerHit = true;
    playerHitTimer = PLAYER_HIT_FLASH_TIME;
}

// Frees the textures from memory. Call this once before CloseWindow().
void UnloadPlayer()
{
    UnloadTexture(playerTexture);
    UnloadTexture(bulletTexture);
}

#endif