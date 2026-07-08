#ifndef GUI_H
#define GUI_H

#include "raylib.h"

// This file holds every screen that isn't core gameplay: the start/greeting
// screen, instructions, the in-game HUD (border + sidebar + score/lives),
// the level-complete banner, and the game-over/win screens.

// ---------- Greeting / start screen ----------
// Draws the title and a clickable Start button.
// Returns true the frame the player clicks Start (or presses ENTER).
bool DrawStartScreen(int screenWidth, int screenHeight)
{
    ClearBackground(BLACK);

    const char* title = "SPACE SHOOTER";
    int titleSize = 50;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, (screenWidth - titleWidth) / 2, 100, titleSize, SKYBLUE);

    const char* subtitle = "10 levels. Survive them all.";
    int subSize = 20;
    int subWidth = MeasureText(subtitle, subSize);
    DrawText(subtitle, (screenWidth - subWidth) / 2, 165, subSize, LIGHTGRAY);

    Rectangle startButton = { (float)(screenWidth / 2 - 90), 260, 180, 55 };
    bool hovering = CheckCollisionPointRec(GetMousePosition(), startButton);

    DrawRectangleRec(startButton, hovering ? SKYBLUE : DARKBLUE);
    DrawRectangleLinesEx(startButton, 2, WHITE);

    const char* startLabel = "START";
    int labelWidth = MeasureText(startLabel, 28);
    DrawText(startLabel, (int)(startButton.x + (startButton.width - labelWidth) / 2),
        (int)(startButton.y + 13), 28, WHITE);

    const char* hint = "Or press ENTER";
    int hintWidth = MeasureText(hint, 16);
    DrawText(hint, (screenWidth - hintWidth) / 2, 330, 16, GRAY);

    return (hovering && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) || IsKeyPressed(KEY_ENTER);
}

// ---------- Instructions ----------
// Returns true the frame the player is ready to continue into the demo level.
bool DrawInstructions(int screenWidth, int screenHeight)
{
    ClearBackground(BLACK);

    DrawText("HOW TO PLAY", 40, 30, 34, SKYBLUE);

    int y = 90;
    int lineGap = 26;
    const char* lines[] = {
        "Move:            LEFT / RIGHT arrows or A / D",
        "Fire (single):   SPACE",
        "Fire (triple):   H",
        "Fire (double):   J",
        "",
        "The boss (Level 10) shoots back - dodge its bullets.",
        "Getting hit, or letting an enemy fly past you off the bottom",
        "of the screen, costs one life. Lose 3 lives and it's game over.",
        "",
        "Earn enough score in a level to advance to the next one.",
        "A demo level first lets you warm up before Level 1.",
        "",
        "The boss (Nightmare, Level 10) goes down only after enough hits.",
        "The dogfight drifting in the background is purely cosmetic.",
    };

    for (int i = 0; i < (int)(sizeof(lines) / sizeof(lines[0])); i++)
    {
        DrawText(lines[i], 40, y, 18, LIGHTGRAY);
        y += lineGap;
    }

    const char* hint = "Press ENTER or click anywhere to begin the demo level";
    int hintWidth = MeasureText(hint, 18);
    DrawText(hint, (screenWidth - hintWidth) / 2, screenHeight - 45, 18, YELLOW);

    return IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

// ---------- In-game HUD ----------

// Draws the white outline around the play area (the region enemies and
// the player move inside).
void DrawPlayAreaBorder(int playAreaWidth, int screenHeight)
{
    DrawRectangleLines(0, 0, playAreaWidth, screenHeight, WHITE);
}

// Draws the sidebar panel plus level name, score, lives, and best score.
void DrawSidebar(int playAreaWidth, int sidebarWidth, int screenHeight, int score, int lives,
    int highScore, const char* levelName)
{
    DrawRectangle(playAreaWidth, 0, sidebarWidth, screenHeight, DARKGRAY);

    DrawText(levelName, playAreaWidth + 10, 20, 18, SKYBLUE);
    DrawText(TextFormat("LIVES: %d", lives), playAreaWidth + 10, 55, 18, WHITE);
    DrawText(TextFormat("SCORE: %d", score), playAreaWidth + 10, 85, 18, WHITE);
    DrawText(TextFormat("BEST: %d", highScore), playAreaWidth + 10, 115, 18, GOLD);
}

// Draws the whole interface in one call: border + sidebar.
void DrawGUI(int playAreaWidth, int sidebarWidth, int screenHeight, int score, int lives,
    int highScore, const char* levelName)
{
    DrawPlayAreaBorder(playAreaWidth, screenHeight);
    DrawSidebar(playAreaWidth, sidebarWidth, screenHeight, score, lives, highScore, levelName);
}

// Brief banner shown for a couple seconds at the start of each level.
void DrawLevelBanner(int screenWidth, const char* levelName, bool isDemo)
{
    const char* text = isDemo ? "DEMO LEVEL - Practice run" : TextFormat("LEVEL: %s", levelName);
    int textSize = 34;
    int textWidth = MeasureText(text, textSize);
    DrawRectangle(0, 200, screenWidth, 60, Fade(BLACK, 0.6f));
    DrawText(text, (screenWidth - textWidth) / 2, 215, textSize, YELLOW);
}

// ---------- End states ----------

// Returns true the frame the player is ready to return to the start screen.
bool DrawGameOverScreen(int screenWidth, int screenHeight, int score, int highScore)
{
    ClearBackground(BLACK);

    const char* title = "GAME OVER";
    int titleWidth = MeasureText(title, 50);
    DrawText(title, (screenWidth - titleWidth) / 2, 150, 50, RED);

    const char* scoreLine = TextFormat("Score: %d     Best: %d", score, highScore);
    int scoreWidth = MeasureText(scoreLine, 24);
    DrawText(scoreLine, (screenWidth - scoreWidth) / 2, 230, 24, WHITE);

    const char* hint = "Press ENTER to return to the start screen";
    int hintWidth = MeasureText(hint, 18);
    DrawText(hint, (screenWidth - hintWidth) / 2, 300, 18, GRAY);

    return IsKeyPressed(KEY_ENTER);
}

// Returns true the frame the player is ready to return to the start screen.
bool DrawWinScreen(int screenWidth, int screenHeight, int score, int highScore)
{
    ClearBackground(BLACK);

    const char* title = "YOU WIN!";
    int titleWidth = MeasureText(title, 50);
    DrawText(title, (screenWidth - titleWidth) / 2, 150, 50, GOLD);

    const char* subtitle = "The Nightmare has fallen.";
    int subWidth = MeasureText(subtitle, 22);
    DrawText(subtitle, (screenWidth - subWidth) / 2, 210, 22, LIGHTGRAY);

    const char* scoreLine = TextFormat("Score: %d     Best: %d", score, highScore);
    int scoreWidth = MeasureText(scoreLine, 24);
    DrawText(scoreLine, (screenWidth - scoreWidth) / 2, 250, 24, WHITE);

    const char* hint = "Press ENTER to return to the start screen";
    int hintWidth = MeasureText(hint, 18);
    DrawText(hint, (screenWidth - hintWidth) / 2, 320, 18, GRAY);

    return IsKeyPressed(KEY_ENTER);
}

#endif