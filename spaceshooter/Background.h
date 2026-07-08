#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"
#include <math.h>

// ---------- Star field settings ----------
const int MAX_STARS = 80;

// ---------- Background state (parallel arrays, no structs) ----------
Texture2D backgroundTexture;
float starX[MAX_STARS];
float starY[MAX_STARS];
float starSize[MAX_STARS];
float starTwinkleSpeed[MAX_STARS];

// ---------- Background war scene ----------
// Purely decorative dogfight happening behind the actual game: small,
// dimmed silhouette ships drift across the background, occasionally
// firing tracer bullets at each other and leaving small explosion puffs
// behind. None of this touches gameplay, score, or lives - it's just
// atmosphere. Reuses the same ship art already in the game (loaded into
// its own dim textures here) so no extra assets are needed.
const int BG_SHIP_COUNT = 6;
const int BG_SHIP_SIZE = 28;
const float BG_SHIP_MIN_SPEED = 25.0f;
const float BG_SHIP_MAX_SPEED = 55.0f;
const float BG_SHIP_ALPHA = 0.45f; // dimmed so it reads as "distant background"

const int BG_BULLET_COUNT = 16;
const float BG_BULLET_SPEED = 180.0f;
const float BG_BULLET_LIFETIME = 1.1f;

const int BG_EXPLOSION_COUNT = 6;
const float BG_EXPLOSION_LIFETIME = 0.4f;

Texture2D bgShipTexture[3]; // 0 = enemy-like, 1 = player-like, 2 = helper-like

float bgShipX[BG_SHIP_COUNT];
float bgShipY[BG_SHIP_COUNT];
float bgShipVX[BG_SHIP_COUNT];
float bgShipVY[BG_SHIP_COUNT];
int bgShipTextureIndex[BG_SHIP_COUNT];
float bgShipShootTimer[BG_SHIP_COUNT];

float bgBulletX[BG_BULLET_COUNT];
float bgBulletY[BG_BULLET_COUNT];
float bgBulletVX[BG_BULLET_COUNT];
float bgBulletVY[BG_BULLET_COUNT];
float bgBulletLife[BG_BULLET_COUNT];
bool bgBulletActive[BG_BULLET_COUNT];

float bgExplosionX[BG_EXPLOSION_COUNT];
float bgExplosionY[BG_EXPLOSION_COUNT];
float bgExplosionLife[BG_EXPLOSION_COUNT];
bool bgExplosionActive[BG_EXPLOSION_COUNT];

float RandomBgFloat(float minVal, float maxVal)
{
    return minVal + ((float)GetRandomValue(0, 10000) / 10000.0f) * (maxVal - minVal);
}

// Places one background ship at a random edge of the play area, heading
// inward at a random angle, with a random ship "look".
void RespawnBgShip(int index, int playAreaWidth, int playAreaHeight)
{
    int side = GetRandomValue(0, 3); // 0=left,1=right,2=top,3=bottom
    float speed = RandomBgFloat(BG_SHIP_MIN_SPEED, BG_SHIP_MAX_SPEED);
    float angle = RandomBgFloat(0.0f, 6.28f);

    if (side == 0) { bgShipX[index] = -BG_SHIP_SIZE; bgShipY[index] = RandomBgFloat(0, (float)playAreaHeight); }
    else if (side == 1) { bgShipX[index] = (float)(playAreaWidth + BG_SHIP_SIZE); bgShipY[index] = RandomBgFloat(0, (float)playAreaHeight); }
    else if (side == 2) { bgShipX[index] = RandomBgFloat(0, (float)playAreaWidth); bgShipY[index] = -BG_SHIP_SIZE; }
    else { bgShipX[index] = RandomBgFloat(0, (float)playAreaWidth); bgShipY[index] = (float)(playAreaHeight + BG_SHIP_SIZE); }

    bgShipVX[index] = cosf(angle) * speed;
    bgShipVY[index] = sinf(angle) * speed;
    bgShipTextureIndex[index] = GetRandomValue(0, 2);
    bgShipShootTimer[index] = RandomBgFloat(0.6f, 2.0f);
}

// Loads the nebula image, scatters random stars, and sets up the
// decorative background dogfight. Call this once, after InitWindow().
void InitBackground(int playAreaWidth, int playAreaHeight)
{
    backgroundTexture = LoadTexture("assets/background.jpg");

    for (int i = 0; i < MAX_STARS; i++)
    {
        starX[i] = (float)GetRandomValue(0, playAreaWidth);
        starY[i] = (float)GetRandomValue(0, playAreaHeight);
        starSize[i] = (float)GetRandomValue(1, 3);
        // Each star blinks at its own random speed so they don't all sync up
        starTwinkleSpeed[i] = (float)GetRandomValue(2, 6) / 2.0f; // 1.0 to 3.0
    }

    bgShipTexture[0] = LoadTexture("assets/enemy_ship.png");
    bgShipTexture[1] = LoadTexture("assets/player_ship.png");
    bgShipTexture[2] = LoadTexture("assets/helper_enemy.png");

    for (int i = 0; i < BG_SHIP_COUNT; i++)
    {
        RespawnBgShip(i, playAreaWidth, playAreaHeight);
        // Scatter initial positions across the field instead of all
        // starting at the edges at once.
        bgShipX[i] = RandomBgFloat(0, (float)playAreaWidth);
        bgShipY[i] = RandomBgFloat(0, (float)playAreaHeight);
    }

    for (int i = 0; i < BG_BULLET_COUNT; i++) bgBulletActive[i] = false;
    for (int i = 0; i < BG_EXPLOSION_COUNT; i++) bgExplosionActive[i] = false;
}

// Fires a dim tracer bullet from a background ship, aimed roughly along
// its current heading (with a little spread so it looks like a dogfight
// rather than perfectly straight lines).
void FireBgBullet(int shipIndex)
{
    for (int i = 0; i < BG_BULLET_COUNT; i++)
    {
        if (!bgBulletActive[i])
        {
            float baseAngle = atan2f(bgShipVY[shipIndex], bgShipVX[shipIndex]);
            float angle = baseAngle + RandomBgFloat(-0.35f, 0.35f);

            bgBulletActive[i] = true;
            bgBulletX[i] = bgShipX[shipIndex] + (BG_SHIP_SIZE / 2.0f);
            bgBulletY[i] = bgShipY[shipIndex] + (BG_SHIP_SIZE / 2.0f);
            bgBulletVX[i] = cosf(angle) * BG_BULLET_SPEED;
            bgBulletVY[i] = sinf(angle) * BG_BULLET_SPEED;
            bgBulletLife[i] = BG_BULLET_LIFETIME;
            break;
        }
    }
}

// Starts a small decorative explosion puff at (x, y).
void SpawnBgExplosion(float x, float y)
{
    for (int i = 0; i < BG_EXPLOSION_COUNT; i++)
    {
        if (!bgExplosionActive[i])
        {
            bgExplosionActive[i] = true;
            bgExplosionX[i] = x;
            bgExplosionY[i] = y;
            bgExplosionLife[i] = BG_EXPLOSION_LIFETIME;
            break;
        }
    }
}

// Draws the nebula background stretched to fill the play area, blinking
// stars, and the decorative background dogfight (ships, tracers, puffs).
void DrawBackground(int playAreaWidth, int playAreaHeight)
{
    Rectangle source = { 0, 0, (float)backgroundTexture.width, (float)backgroundTexture.height };
    Rectangle dest = { 0, 0, (float)playAreaWidth, (float)playAreaHeight };
    Vector2 origin = { 0, 0 };
    DrawTexturePro(backgroundTexture, source, dest, origin, 0.0f, WHITE);

    for (int i = 0; i < MAX_STARS; i++)
    {
        // sinf() cycles smoothly between -1 and 1; we shift it to 0..1
        // so it works as a brightness value. Adding "i" offsets each
        // star's cycle so they don't all blink in sync.
        float brightness = (sinf((float)GetTime() * starTwinkleSpeed[i] + i) + 1.0f) / 2.0f;
        Color starColor = Fade(WHITE, brightness);
        DrawCircle((int)starX[i], (int)starY[i], starSize[i], starColor);
    }

    float dt = GetFrameTime();

    // ---- Background ships: drift across, occasionally fire, wrap/respawn ----
    for (int i = 0; i < BG_SHIP_COUNT; i++)
    {
        bgShipX[i] += bgShipVX[i] * dt;
        bgShipY[i] += bgShipVY[i] * dt;

        bgShipShootTimer[i] -= dt;
        if (bgShipShootTimer[i] <= 0.0f)
        {
            FireBgBullet(i);
            bgShipShootTimer[i] = RandomBgFloat(0.6f, 2.0f);
        }

        // Respawn once it drifts well off any edge of the play area.
        if (bgShipX[i] < -BG_SHIP_SIZE * 2 || bgShipX[i] > playAreaWidth + BG_SHIP_SIZE * 2 ||
            bgShipY[i] < -BG_SHIP_SIZE * 2 || bgShipY[i] > playAreaHeight + BG_SHIP_SIZE * 2)
        {
            RespawnBgShip(i, playAreaWidth, playAreaHeight);
        }

        Texture2D tex = bgShipTexture[bgShipTextureIndex[i]];
        Rectangle shipSource = { 0, 0, (float)tex.width, (float)tex.height };
        Rectangle shipDest = { bgShipX[i], bgShipY[i], (float)BG_SHIP_SIZE, (float)BG_SHIP_SIZE };
        Vector2 shipOrigin = { BG_SHIP_SIZE / 2.0f, BG_SHIP_SIZE / 2.0f };

        // Rotate the sprite to face its direction of travel.
        float angleDeg = atan2f(bgShipVY[i], bgShipVX[i]) * RAD2DEG + 90.0f;

        DrawTexturePro(tex, shipSource, shipDest, shipOrigin, angleDeg, Fade(WHITE, BG_SHIP_ALPHA));
    }

    // ---- Background tracer bullets ----
    for (int i = 0; i < BG_BULLET_COUNT; i++)
    {
        if (!bgBulletActive[i]) continue;

        bgBulletX[i] += bgBulletVX[i] * dt;
        bgBulletY[i] += bgBulletVY[i] * dt;
        bgBulletLife[i] -= dt;

        if (bgBulletLife[i] <= 0.0f)
        {
            bgBulletActive[i] = false;
            // Most tracers just fade out, but sometimes one "connects"
            // and leaves a small puff behind, like a stray hit.
            if (GetRandomValue(0, 100) < 35)
            {
                SpawnBgExplosion(bgBulletX[i], bgBulletY[i]);
            }
            continue;
        }

        Vector2 head = { bgBulletX[i], bgBulletY[i] };
        Vector2 tail = { bgBulletX[i] - bgBulletVX[i] * 0.03f, bgBulletY[i] - bgBulletVY[i] * 0.03f };
        DrawLineEx(head, tail, 2.0f, Fade(SKYBLUE, 0.6f));
    }

    // ---- Background explosion puffs ----
    for (int i = 0; i < BG_EXPLOSION_COUNT; i++)
    {
        if (!bgExplosionActive[i]) continue;

        bgExplosionLife[i] -= dt;
        if (bgExplosionLife[i] <= 0.0f)
        {
            bgExplosionActive[i] = false;
            continue;
        }

        float fraction = bgExplosionLife[i] / BG_EXPLOSION_LIFETIME; // 1 -> 0
        float radius = (1.0f - fraction) * 14.0f + 3.0f;
        Color puffColor = Fade(Color{ 255, 160, 60, 255 }, fraction * 0.7f);
        DrawCircle((int)bgExplosionX[i], (int)bgExplosionY[i], radius, puffColor);
    }
}

// Frees background-related textures. Call this once before CloseWindow().
void UnloadBackground()
{
    UnloadTexture(backgroundTexture);
    UnloadTexture(bgShipTexture[0]);
    UnloadTexture(bgShipTexture[1]);
    UnloadTexture(bgShipTexture[2]);
}

#endif