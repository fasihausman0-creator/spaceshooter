#include "raylib.h"
#include "GameState.h"
#include "Levels.h"
#include "HighScore.h"
#include "Audio.h"
#include "Background.h"
#include "Player.h"
#include "Enemy.h"
#include "EnemyBullets.h"
#include "Explosion.h"
#include "GUI.h"

// ---------- Screen / layout settings ----------
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int SIDEBAR_WIDTH = 150;
const int PLAY_AREA_WIDTH = SCREEN_WIDTH - SIDEBAR_WIDTH;

// How many kills clear the demo level (levels 1-9 use a score target
// instead - see Levels.h; level 10 is cleared by destroying the boss).
const int DEMO_LEVEL_KILL_TARGET = 5;

// How long the "LEVEL COMPLETE!" banner shows before the next level starts.
const float LEVEL_TRANSITION_TIME = 1.5f;

int lives = PLAYER_MAX_LIVES;
int currentLevel = DEMO_LEVEL;
int levelStartScore = 0;
int highScore = 0;
GameState state = STATE_START_SCREEN;
float levelBannerTimer = 0.0f;
float levelTransitionTimer = 0.0f;
int nextLevelAfterTransition = FIRST_LEVEL;

// Configures and resets everything needed to begin the given level
// (0 = demo, 1-10 = the real levels).
void StartLevel(int level)
{
    currentLevel = level;
    bool isBoss = (level == BOSS_LEVEL);
    float speed = GetEnemySpeedForLevel(level);
    int helperTarget = GetHelperCountForLevel(level);

    StartEnemiesForLevel(level, PLAY_AREA_WIDTH, speed, helperTarget, isBoss);
    ResetEnemyBullets();
    ResetPlayerForLevel(PLAY_AREA_WIDTH, SCREEN_HEIGHT);

    levelStartScore = score;
    levelBannerTimer = 2.0f;
}

// Resets lives/score and jumps straight into the demo level.
void StartNewGame()
{
    lives = PLAYER_MAX_LIVES;
    score = 0;
    StartLevel(DEMO_LEVEL);
    state = STATE_PLAYING;
}

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Shooter");
    SetTargetFPS(60);
    InitAudioDevice();

    InitAudio();
    InitBackground(PLAY_AREA_WIDTH, SCREEN_HEIGHT);
    InitPlayer(PLAY_AREA_WIDTH, SCREEN_HEIGHT);
    InitEnemyTextures();
    InitEnemyBullets();
    InitExplosions();

    highScore = LoadHighScore();

    while (!WindowShouldClose())
    {
        // ---------- Update ----------
        UpdateAudio();

        if (state == STATE_PLAYING)
        {
            UpdatePlayer(PLAY_AREA_WIDTH);
            bool crossedBottom = UpdateEnemies(PLAY_AREA_WIDTH, SCREEN_HEIGHT);
            UpdateMasterShip(PLAY_AREA_WIDTH);
            UpdateBullets();
            UpdateExplosions();
            bool hitByEnemyBullet = UpdateEnemyBullets(SCREEN_HEIGHT);

            if (levelBannerTimer > 0.0f)
            {
                levelBannerTimer -= GetFrameTime();
            }

            if (IsKeyPressed(KEY_SPACE)) FireBullet();
            if (IsKeyPressed(KEY_H)) FireBulletBurst(3);
            if (IsKeyPressed(KEY_J)) FireBulletBurst(2);

            // Player bullets vs regular/helper enemies and the boss
            for (int i = 0; i < MAX_BULLETS; i++)
            {
                if (!bulletActive[i]) continue;

                for (int slot = 0; slot < MAX_ENEMY_SLOTS; slot++)
                {
                    if (CheckEnemySlotHit(bulletX[i], bulletY[i], BULLET_WIDTH, BULLET_HEIGHT, slot))
                    {
                        bulletActive[i] = false;
                        float hitX = enemySlotX[slot] + 20;
                        float hitY = enemySlotY[slot] + 20;
                        KillEnemySlot(slot, PLAY_AREA_WIDTH);
                        SpawnExplosion(hitX, hitY);
                        break;
                    }
                }

                if (bulletActive[i] && CheckMasterHit(bulletX[i], bulletY[i], BULLET_WIDTH, BULLET_HEIGHT))
                {
                    bulletActive[i] = false;
                    SpawnExplosion(masterX + MASTER_WIDTH / 2.0f, masterY + MASTER_HEIGHT / 2.0f);
                    DamageMasterShip();
                }
            }

            // Direct collisions: any enemy, helper, or the boss touching the player ship
            bool directHit = false;
            for (int slot = 0; slot < MAX_ENEMY_SLOTS; slot++)
            {
                if (!enemySlotActive[slot]) continue;

                int width = (enemySlotType[slot] == ENEMY_NORMAL) ? ENEMY_SHIP_WIDTH : HELPER_SHIP_WIDTH;
                int height = (enemySlotType[slot] == ENEMY_NORMAL) ? ENEMY_SHIP_HEIGHT : HELPER_SHIP_HEIGHT;

                if (CheckPlayerHit(enemySlotX[slot], enemySlotY[slot], width, height))
                {
                    directHit = true;
                }
            }
            if (masterActive && CheckPlayerHit(masterX, masterY, MASTER_WIDTH, MASTER_HEIGHT))
            {
                directHit = true;
            }

            if (hitByEnemyBullet || crossedBottom || directHit)
            {
                lives--;
                RegisterPlayerHit();
                SpawnExplosion(playerX + PLAYER_WIDTH / 2.0f, playerY + PLAYER_HEIGHT / 2.0f);
            }

            // ---------- Win / lose / level-complete checks ----------
            if (lives <= 0)
            {
                highScore = UpdateHighScore(score, highScore);
                state = STATE_GAME_OVER;
            }
            else if (currentLevel == BOSS_LEVEL && !masterActive && masterHealth <= 0)
            {
                highScore = UpdateHighScore(score, highScore);
                state = STATE_WIN;
            }
            else if (currentLevel == DEMO_LEVEL && enemiesKilledThisLevel >= DEMO_LEVEL_KILL_TARGET)
            {
                nextLevelAfterTransition = FIRST_LEVEL;
                levelTransitionTimer = LEVEL_TRANSITION_TIME;
                state = STATE_LEVEL_COMPLETE;
            }
            else if (currentLevel != DEMO_LEVEL && currentLevel != BOSS_LEVEL &&
                (score - levelStartScore) >= GetScoreTargetForLevel(currentLevel))
            {
                nextLevelAfterTransition = currentLevel + 1;
                levelTransitionTimer = LEVEL_TRANSITION_TIME;
                state = STATE_LEVEL_COMPLETE;
            }
        }
        else if (state == STATE_LEVEL_COMPLETE)
        {
            levelTransitionTimer -= GetFrameTime();
            if (levelTransitionTimer <= 0.0f)
            {
                StartLevel(nextLevelAfterTransition);
                state = STATE_PLAYING;
            }
        }
        // STATE_START_SCREEN, STATE_INSTRUCTIONS, STATE_GAME_OVER, and STATE_WIN
        // are all handled entirely in the draw section below, since their
        // "update" is just reading input for a button/key press.

        // ---------- Draw ----------
        BeginDrawing();

        if (state == STATE_START_SCREEN)
        {
            if (DrawStartScreen(SCREEN_WIDTH, SCREEN_HEIGHT))
            {
                state = STATE_INSTRUCTIONS;
            }
        }
        else if (state == STATE_INSTRUCTIONS)
        {
            if (DrawInstructions(SCREEN_WIDTH, SCREEN_HEIGHT))
            {
                StartNewGame();
            }
        }
        else if (state == STATE_PLAYING || state == STATE_LEVEL_COMPLETE)
        {
            ClearBackground(BLACK);

            DrawBackground(PLAY_AREA_WIDTH, SCREEN_HEIGHT);
            DrawGUI(PLAY_AREA_WIDTH, SIDEBAR_WIDTH, SCREEN_HEIGHT, score, lives, highScore,
                LEVEL_NAMES[currentLevel]);

            DrawEnemies();
            DrawMasterShip();
            DrawEnemyBullets();
            DrawBullets();
            DrawPlayer();
            DrawExplosions();

            if (levelBannerTimer > 0.0f)
            {
                DrawLevelBanner(SCREEN_WIDTH, LEVEL_NAMES[currentLevel], currentLevel == DEMO_LEVEL);
            }

            if (state == STATE_LEVEL_COMPLETE)
            {
                const char* text = "LEVEL COMPLETE!";
                int textWidth = MeasureText(text, 36);
                DrawRectangle(0, 250, SCREEN_WIDTH, 60, Fade(BLACK, 0.7f));
                DrawText(text, (SCREEN_WIDTH - textWidth) / 2, 265, 36, GREEN);
            }
        }
        else if (state == STATE_GAME_OVER)
        {
            if (DrawGameOverScreen(SCREEN_WIDTH, SCREEN_HEIGHT, score, highScore))
            {
                state = STATE_START_SCREEN;
            }
        }
        else if (state == STATE_WIN)
        {
            if (DrawWinScreen(SCREEN_WIDTH, SCREEN_HEIGHT, score, highScore))
            {
                state = STATE_START_SCREEN;
            }
        }

        EndDrawing();
    }

    UnloadBackground();
    UnloadPlayer();
    UnloadEnemy();
    UnloadEnemyBullets();
    UnloadExplosions();
    UnloadAudio();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}