// Main.cpp : entry point of the FSNCPP game AI project.
// Main only opens the window and runs the game loop.
// Everything that exists and happens in the game lives in the World (see World/World.h).

#include "raylib.h"        // raylib: window, timing and drawing functions
#include "World/World.h"   // the World owns, updates and draws everything in the game

int main()
{
    // Size of the window in pixels.
    const int windowWidth = 1280;
    const int windowHeight = 720;

    // Create the window and the OpenGL context. Nothing can be drawn before this call.
    InitWindow(windowWidth, windowHeight, "FSNCPP - Game AI");

    // Run the loop at 60 frames per second at most.
    SetTargetFPS(60);

    // The one and only World. 
    World world;

    // The game loop: runs once per frame until the window is closed or Escape is pressed.
    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        //  Update (input, decisions, movement).
        world.Update(deltaTime);

        // Draw
        BeginDrawing();   // start a new frame
        world.Draw();
        EndDrawing();     // show the finished frame on screen
    }

    CloseWindow();
    return 0;
}
