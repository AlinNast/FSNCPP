// World.cpp : what the World does every frame (see World.h for the overview).

#include "World/World.h"

// Updates the whole world
void World::Update(float deltaTime)
{

	// ---- Input ----
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        lastClickPosition = GetMousePosition();   // pixels from the top left corner of the window
        hasBeenClicked = true;
    }
}

void World::Draw() const
{
    // Erase the previous frame.
    ClearBackground(backgroundColor);

    // obstacles here later

    // The debug text is drawn last so it stays on top of everything else.
    DrawDebugInformation();
}

void World::DrawDebugInformation() const
{
    // Layout shared by every line of text.
    const int textLeft = 10;      // pixels from the left edge of the window
    const int firstLineTop = 10;  // pixels from the top edge of the window
    const int lineHeight = 30;    // vertical distance between two lines of text
    const int fontSize = 20;

    

    // where the last click happened.
    if (hasBeenClicked)
    {
        DrawText(TextFormat("Last click: x = %.0f, y = %.0f", lastClickPosition.x, lastClickPosition.y),
            textLeft, firstLineTop + lineHeight, fontSize, GRAY);
    }
    

    // Frame rate in the top right corner.
    DrawFPS(GetScreenWidth() - 100, firstLineTop);
}
