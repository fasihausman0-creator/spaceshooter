#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include <math.h>
#include "EnemyBullets.h"

// ---------- Enemy pool settings ----------
// Regular ships and helper ships share one pool of slots. Only a handful
// are ever active on screen at once per level; when one is destroyed or
// flies off the bottom of the play area, a fresh one respawns from the top
// (requirement: crossing the bottom of the window costs a life, but the
// wave keeps coming rather than the level running dry).
const int MAX_ENEMY_SLOTS = 20;
const int ENEMY_SHIP_WIDTH = 45;
const int ENEMY_SHIP_HEIGHT = 45;
const int HELPER_SHIP_WIDTH = 34;
const int HELPER_SHIP_HEIGHT = 34;

enum EnemyType { ENEMY_NONE = 0, ENEMY_NORMAL, ENEMY_HELPER };

bool enemySlotActive[MAX_ENEMY_SLOTS];
EnemyType enemySlotType[MAX_ENEMY_SLOTS];
float enemySlotX[MAX_ENEMY_SLOTS];
float enemySlotY[MAX_ENEMY_SLOTS];

Texture2D enemyTexture;
Texture2D helperTexture;

// ---------- Master ship (boss, level 10 only) ----------
Texture2D masterTexture;
const int MASTER_WIDTH = 110;
const int MASTER_HEIGHT = 90;
const int MASTER_MAX_HEALTH = 20;
bool masterActive = false;
int masterHealth = 0;
float masterX = 0;
float masterY = 0;
float masterZigzagPhase = 0.0f;
float masterShootTimer = 0.0f;

// ---------- Level-driven tuning (set at the start of each level) ----------
float currentEnemySpeed = 1.5f;
int currentHelperTarget = 0;
int currentNormalTarget = 3;
int score = 0;
int enemiesKilledThisLevel = 0;

// ---------- Shooting tuning ----------
const float MASTER_SHOOT_MIN_INTERVAL = 0.6f;
const float MASTER_SHOOT_MAX_INTERVAL = 1.4f;

// Random float in [minVal, maxVal].
float RandomFloatInRange(float minVal, float maxVal)
{
    return minVal + ((float)GetRandomValue(0, 10000) / 10000.0f) * (maxVal - minVal);
}

// Loads all enemy-related textures. Call this once, after InitWindow().
void InitEnemyTextures()
{
    enemyTexture = LoadTexture("assets/enemy_ship.png");
    helperTexture = LoadTexture("assets/helper_enemy.png");
    masterTexture = LoadTexture("assets/enemy_master_ship.png");
}

// Spawns one enemy of the given type at a random x, just above the top
// of the play area, into the first free slot.
void SpawnEnemySlot(EnemyType type, int playAreaWidth)
{
    int width = (type == ENEMY_NORMAL) ? ENEMY_SHIP_WIDTH : HELPER_SHIP_WIDTH;

    for (int i = 0; i < MAX_ENEMY_SLOTS; i++)
    {
        if (!enemySlotActive[i])
        {
            enemySlotActive[i] = true;
            enemySlotType[i] = type;
            enemySlotX[i] = (float)GetRandomValue(0, playAreaWidth - width);
            enemySlotY[i] = (float)GetRandomValue(-200, -20);
            break;
        }
    }
}

// Sets up enemies for the start of a level. Level 0 is the demo level.
// isBossLevel should only be true for level 10.
void StartEnemiesForLevel(int level, int playAreaWidth, float enemySpeed, int helperTarget, bool isBossLevel)
{
    for (int i = 0; i < MAX_ENEMY_SLOTS; i++)
    {
        enemySlotActive[i] = false;
    }

    currentEnemySpeed = enemySpeed;
    currentHelperTarget = helperTarget;
    currentNormalTarget = isBossLevel ? 2 : 3; // fewer regular ships while the boss is out
    enemiesKilledThisLevel = 0;

    for (int i = 0; i < currentNormalTarget; i++) SpawnEnemySlot(ENEMY_NORMAL, playAreaWidth);
    for (int i = 0; i < currentHelperTarget; i++) SpawnEnemySlot(ENEMY_HELPER, playAreaWidth);

    masterActive = isBossLevel;
    masterHealth = MASTER_MAX_HEALTH;
    masterX = (playAreaWidth / 2.0f) - (MASTER_WIDTH / 2.0f);
    masterY = 40.0f;
    masterZigzagPhase = 0.0f;
    masterShootTimer = RandomFloatInRange(MASTER_SHOOT_MIN_INTERVAL, MASTER_SHOOT_MAX_INTERVAL);
}

// Moves every active enemy straight down the play area at a constant
// speed (no left/right movement). Regular and helper ships never shoot -
// only the master ship does (see UpdateMasterShip). Anything that reaches
// the bottom of the play area is recycled back to the top and reported
// so main.cpp can dock a life.
// Returns true the frame any enemy crosses the bottom edge.
bool UpdateEnemies(int playAreaWidth, int playAreaHeight)
{
    bool crossedBottom = false;

    for (int i = 0; i < MAX_ENEMY_SLOTS; i++)
    {
        if (!enemySlotActive[i]) continue;

        int width = (enemySlotType[i] == ENEMY_NORMAL) ? ENEMY_SHIP_WIDTH : HELPER_SHIP_WIDTH;

        enemySlotY[i] += currentEnemySpeed;

        // Only the master ship shoots - regular and helper ships never fire.

        if (enemySlotY[i] > playAreaHeight)
        {
            crossedBottom = true;
            enemySlotY[i] = (float)GetRandomValue(-200, -20);
            enemySlotX[i] = (float)GetRandomValue(0, playAreaWidth - width);
        }
    }

    return crossedBottom;
}

// Moves and fires the boss. The master ship hovers in the upper part of
// the play area zigzagging side to side, rather than descending like the
// regular waves, so the boss fight stays a sustained encounter.
void UpdateMasterShip(int playAreaWidth)
{
    if (!masterActive) return;

    float time = (float)GetTime();
    masterX += sinf(time * 1.5f + masterZigzagPhase) * (currentEnemySpeed * 1.5f);
    if (masterX < 0) masterX = 0;
    if (masterX > playAreaWidth - MASTER_WIDTH) masterX = (float)(playAreaWidth - MASTER_WIDTH);

    masterShootTimer -= GetFrameTime();
    if (masterShootTimer <= 0.0f)
    {
        // Fires from both "wings" at once to feel like a boss.
        SpawnEnemyBullet(masterX + (MASTER_WIDTH * 0.25f), masterY + MASTER_HEIGHT);
        SpawnEnemyBullet(masterX + (MASTER_WIDTH * 0.75f), masterY + MASTER_HEIGHT);
        masterShootTimer = RandomFloatInRange(MASTER_SHOOT_MIN_INTERVAL, MASTER_SHOOT_MAX_INTERVAL);
    }
}

// Rectangle-overlap test between a bullet and one enemy slot.
bool CheckEnemySlotHit(float bulletX, float bulletY, int bulletWidth, int bulletHeight, int slot)
{
    if (!enemySlotActive[slot]) return false;

    int width = (enemySlotType[slot] == ENEMY_NORMAL) ? ENEMY_SHIP_WIDTH : HELPER_SHIP_WIDTH;
    int height = (enemySlotType[slot] == ENEMY_NORMAL) ? ENEMY_SHIP_HEIGHT : HELPER_SHIP_HEIGHT;

    bool overlapX = (bulletX < enemySlotX[slot] + width) && (bulletX + bulletWidth > enemySlotX[slot]);
    bool overlapY = (bulletY < enemySlotY[slot] + height) && (bulletY + bulletHeight > enemySlotY[slot]);
    return overlapX && overlapY;
}

// Destroys an enemy slot (after a confirmed bullet hit), adds score, and
// respawns its replacement so the level keeps up the pressure.
void KillEnemySlot(int slot, int playAreaWidth)
{
    EnemyType type = enemySlotType[slot];
    enemySlotActive[slot] = false;
    enemiesKilledThisLevel++;
    score += (type == ENEMY_NORMAL) ? 10 : 15;
    SpawnEnemySlot(type, playAreaWidth);
}

// Rectangle-overlap test between a bullet and the boss.
bool CheckMasterHit(float bulletX, float bulletY, int bulletWidth, int bulletHeight)
{
    if (!masterActive) return false;

    bool overlapX = (bulletX < masterX + MASTER_WIDTH) && (bulletX + bulletWidth > masterX);
    bool overlapY = (bulletY < masterY + MASTER_HEIGHT) && (bulletY + bulletHeight > masterY);
    return overlapX && overlapY;
}

// Applies one hit to the boss. Returns true if that hit destroyed it.
bool DamageMasterShip()
{
    masterHealth--;
    score += 25;

    if (masterHealth <= 0)
    {
        masterActive = false;
        return true;
    }
    return false;
}

// Draws every active regular/helper enemy.
void DrawEnemies()
{
    for (int i = 0; i < MAX_ENEMY_SLOTS; i++)
    {
        if (!enemySlotActive[i]) continue;

        Texture2D tex = (enemySlotType[i] == ENEMY_NORMAL) ? enemyTexture : helperTexture;
        int width = (enemySlotType[i] == ENEMY_NORMAL) ? ENEMY_SHIP_WIDTH : HELPER_SHIP_WIDTH;
        int height = (enemySlotType[i] == ENEMY_NORMAL) ? ENEMY_SHIP_HEIGHT : HELPER_SHIP_HEIGHT;

        Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
        Rectangle dest = { enemySlotX[i], enemySlotY[i], (float)width, (float)height };
        Vector2 origin = { 0, 0 };

        DrawTexturePro(tex, source, dest, origin, 0.0f, WHITE);
    }
}

// Draws the boss plus a small health bar above it.
void DrawMasterShip()
{
    if (!masterActive) return;

    Rectangle source = { 0, 0, (float)masterTexture.width, (float)masterTexture.height };
    Rectangle dest = { masterX, masterY, (float)MASTER_WIDTH, (float)MASTER_HEIGHT };
    Vector2 origin = { 0, 0 };
    DrawTexturePro(masterTexture, source, dest, origin, 0.0f, WHITE);

    float barWidth = (float)MASTER_WIDTH;
    float healthFraction = (float)masterHealth / (float)MASTER_MAX_HEALTH;
    DrawRectangle((int)masterX, (int)(masterY - 12), (int)barWidth, 6, DARKGRAY);
    DrawRectangle((int)masterX, (int)(masterY - 12), (int)(barWidth * healthFraction), 6, RED);
}

// Frees enemy-related textures. Call this once before CloseWindow().
void UnloadEnemy()
{
    UnloadTexture(enemyTexture);
    UnloadTexture(helperTexture);
    UnloadTexture(masterTexture);
}

#endif