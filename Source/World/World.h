// World.h : the World owns, updates and draws everything that exists in the game.
//
// Main.cpp only creates one World and calls Update and Draw on it every frame,
// so all the game logic stays out of main.
//
// For now the World is empty: it only clears the background and shows some debug text.
// The next steps add the Characters (step 2), and later the obstacles and the town locations.

#pragma once

#include "raylib.h"   // Vector2 (a 2D position) and Color

class World
{
public:
    /// <summary>
    /// Moves everything in the world forward by one frame.
    /// Called once per frame by the game loop in Main.cpp, before Draw.
    /// </summary>
    /// <param name="deltaTime">Seconds since the previous frame (about 0.016 at 60 frames per second).</param>
    void Update(float deltaTime);

    /// <summary>
    /// Draws everything in the world.
    /// Must be called between BeginDrawing() and EndDrawing().
    /// </summary>
    void Draw() const;

private:
    /// <summary>
    /// Draws the helper text: live mouse position, last click position and frame rate.
    /// </summary>
    void DrawDebugInformation() const;

    // Colour used to erase the screen at the start of every frame.
    Color backgroundColor = RAYWHITE;

    // Where the left mouse button was clicked last, so it can be shown on screen every frame.
    // Temporary: in step 4 the clicks go to the ClickToMoveController instead.
    Vector2 lastClickPosition = { 0.0f, 0.0f };

    // False until the first click, so the debug text can say "none yet" instead of showing (0, 0).
    bool hasBeenClicked = false;
};
