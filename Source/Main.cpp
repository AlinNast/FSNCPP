
#include "raylib.h"   // raylib: window, input and drawing functions
#include <cstdio>     // std::printf, to write the clicked position in the console
#include <vector>     // std::vector, to remember every clicked position

int main()
{
    // Size of the window in pixels.
    const int windowWidth = 1280;
    const int windowHeight = 720;

    // Create the window and the OpenGL context. Nothing can be drawn before this call.
    InitWindow(windowWidth, windowHeight, "Test");

    SetTargetFPS(60);


    // The game loop: runs once per frame 
    while (!WindowShouldClose())
    {
        /// ---------- INPUT -----------

		///// MOUSE INPUT
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            // Position of the mouse cursor inside the window, in pixels from the top left corner.
            Vector2 mousePosition = GetMousePosition();
            DrawText(TextFormat("Mouse click: x = %.0f, y = %.0f", mousePosition.x, mousePosition.y), 10, 80, 20, GRAY);


        }

        // ---------- Draw (show the data on screen) ----------

        ClearBackground(RAYWHITE);      // Erase the previous frame
        BeginDrawing();                 // Start a new frame

        // Always show the live mouse position and the frame rate, handy for debugging.
        Vector2 currentMousePosition = GetMousePosition();
        DrawText(TextFormat("Mouse: x = %.0f, y = %.0f", currentMousePosition.x, currentMousePosition.y), 10, 40, 20, GRAY);
        DrawFPS(windowWidth - 100, 10);


        EndDrawing();                   // Show the finished frame on screen
    }

    // Close the window and release the OpenGL context.
    CloseWindow();
    return 0;
}
