#pragma once
#ifndef ENEMY_BULLETS_H
#define ENEMY_BULLETS_H

#include "raylib.h"
#include "Player.h"

const int MAX_ENEMY_BULLETS = 30;
const int ENEMY_BULLET_WIDTH = 10;
const int ENEMY_BULLET_HEIGHT = 20;

// Requirement: the master ship shoots at half the speed of the
// player's bullets. Regular and helper enemy ships never fire.
const float ENEMY_BULLET_SPEED = BULLET_SPEED / 2.0f;

float enemyBulletX[MAX_ENEMY_BULLETS];
float enemyBulletY[MAX_ENEMY_BULLETS];
bool enemyBulletActive[MAX_ENEMY_BULLETS];
Texture2D enemyBulletTexture;

// Loads the enemy bullet art (reuses the player's bullet sprite, tinted
// red when drawn, so no extra asset is required) and clears all slots.
void InitEnemyBullets()
{
    enemyBulletTexture = LoadTexture("assets/bullet.png");
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        enemyBulletActive[i] = false;
    }
}

// Clears all enemy bullets. Call at the start of every level.
void ResetEnemyBullets()
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        enemyBulletActive[i] = false;
    }
}

// Spawns one enemy bullet at (x, y), moving straight down.
void SpawnEnemyBullet(float x, float y)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (!enemyBulletActive[i])
        {
            enemyBulletActive[i] = true;
            enemyBulletX[i] = x;
            enemyBulletY[i] = y;
            break;
        }
    }
}

// Moves enemy bullets down the screen, deactivates them once off-screen,
// and checks each one against the player.
// Returns true the frame the player is hit by one, so main.cpp can
// deduct a life.
bool UpdateEnemyBullets(int screenHeight)
{
    bool hitPlayer = false;

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (!enemyBulletActive[i]) continue;

        enemyBulletY[i] += ENEMY_BULLET_SPEED;

        if (enemyBulletY[i] > screenHeight)
        {
            enemyBulletActive[i] = false;
            continue;
        }

        if (CheckPlayerHit(enemyBulletX[i], enemyBulletY[i], ENEMY_BULLET_WIDTH, ENEMY_BULLET_HEIGHT))
        {
            enemyBulletActive[i] = false;
            hitPlayer = true;
        }
    }

    return hitPlayer;
}

// Draws every active enemy bullet, tinted red so it reads differently
// from the player's blue bolts.
void DrawEnemyBullets()
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (enemyBulletActive[i])
        {
            Rectangle source = { 0, 0, (float)enemyBulletTexture.width, (float)enemyBulletTexture.height };
            Rectangle dest = { enemyBulletX[i], enemyBulletY[i], (float)ENEMY_BULLET_WIDTH, (float)ENEMY_BULLET_HEIGHT };
            Vector2 origin = { 0, 0 };

            DrawTexturePro(enemyBulletTexture, source, dest, origin, 0.0f, RED);
        }
    }
}

// Frees the enemy bullet texture. Call this once before CloseWindow().
void UnloadEnemyBullets()
{
    UnloadTexture(enemyBulletTexture);
}

#endif