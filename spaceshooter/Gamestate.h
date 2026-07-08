#pragma once
#ifndef GAME_STATE_H
#define GAME_STATE_H

// The whole game is one big state machine driven from main.cpp.
enum GameState
{
    STATE_START_SCREEN,   // greeting window with the Start button
    STATE_INSTRUCTIONS,   // how-to-play screen shown before the demo level
    STATE_PLAYING,        // demo level or levels 1-10
    STATE_LEVEL_COMPLETE, // brief banner shown between levels
    STATE_GAME_OVER,      // shown when lives reach 0
    STATE_WIN             // shown after the level 10 boss is destroyed
};

#endif#pragma once
