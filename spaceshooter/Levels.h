#pragma once
#ifndef LEVELS_H
#define LEVELS_H

// ---------- Level identity ----------
// Level 0 is a practice "Demo" level shown before Level 1 starts.
// Levels 1-10 are the real game, named by rising difficulty.
const int DEMO_LEVEL = 0;
const int FIRST_LEVEL = 1;
const int LAST_LEVEL = 10;
const int BOSS_LEVEL = 10; // the master ship only appears on this level

const char* LEVEL_NAMES[] = {
    "Demo",
    "Cadet",
    "Rookie",
    "Pilot",
    "Veteran",
    "Ace",
    "Elite",
    "Specialist",
    "Warlord",
    "Commander",
    "Nightmare"
};

// Base enemy speed, and how much faster enemies get with each level.
const float BASE_ENEMY_SPEED = 1.0f;
const float ENEMY_SPEED_STEP_PER_LEVEL = 0.15f;

// Returns the enemy movement speed for a given level.
// The demo level always runs at the base speed.
float GetEnemySpeedForLevel(int level)
{
    if (level <= 0) return BASE_ENEMY_SPEED;
    return BASE_ENEMY_SPEED + (ENEMY_SPEED_STEP_PER_LEVEL * (level - 1));
}

// Returns how many helper ships should be kept active at once for a level.
// Requirement: helpers start at level 2, growing by 2 per level.
// Capped so the screen never becomes literally unplayable.
int GetHelperCountForLevel(int level)
{
    if (level < 2) return 0;
    int count = 2 * (level - 1);
    const int HELPER_CAP = 6;
    if (count > HELPER_CAP) count = HELPER_CAP;
    return count;
}

// How much score must be earned during a level before it's cleared.
// (Level 10 is cleared by destroying the master ship instead - see main.cpp.)
const int SCORE_TARGET_PER_LEVEL = 200;

int GetScoreTargetForLevel(int level)
{
    return SCORE_TARGET_PER_LEVEL * level;
}

#endif