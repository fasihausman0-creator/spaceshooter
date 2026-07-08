#pragma once
#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <cstdio>

const char* HIGHSCORE_FILE = "highscore.txt";

// Reads the saved high score from disk.
// Returns 0 if the file doesn't exist yet (first time playing).
int LoadHighScore()
{
    int saved = 0;
    FILE* file = NULL;

#if defined(_MSC_VER)
    fopen_s(&file, HIGHSCORE_FILE, "r");
#else
    file = fopen(HIGHSCORE_FILE, "r");
#endif

    if (file != NULL)
    {
#if defined(_MSC_VER)
        if (fscanf_s(file, "%d", &saved) != 1)
#else
        if (fscanf(file, "%d", &saved) != 1)
#endif
        {
            saved = 0; // file existed but was empty/corrupt - fail safe
        }
        fclose(file);
    }
    return saved;
}

// Overwrites the high score file with a new value.
void SaveHighScore(int newHighScore)
{
    FILE* file = NULL;

#if defined(_MSC_VER)
    fopen_s(&file, HIGHSCORE_FILE, "w");
#else
    file = fopen(HIGHSCORE_FILE, "w");
#endif

    if (file != NULL)
    {
        fprintf(file, "%d", newHighScore);
        fclose(file);
    }
}

// Call this whenever the score might have changed (e.g. on game over/win).
// Saves to disk only if the new score actually beats the old one.
// Returns whichever score is now the high score.
int UpdateHighScore(int currentScore, int currentHighScore)
{
    if (currentScore > currentHighScore)
    {
        SaveHighScore(currentScore);
        return currentScore;
    }
    return currentHighScore;
}

#endif