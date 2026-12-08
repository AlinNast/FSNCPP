// World.cpp : what the World does every frame (see World.h for the overview).

#include "World/World.h"

World::World()
{
    // The window already exists, so its size is known
    const Vector2 windowCenter = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

    SpawnCharacter("Anna", windowCenter, SKYBLUE);
}

Character& World::SpawnCharacter(const std::string& name, Vector2 position, Color bodyColor)
{
    // std::make_unique creates the Character and wraps it in a unique_ptr,
    characters.push_back(std::make_unique<Character>(name, position, bodyColor));

    // back() is the last element of the list, which is the character we just added.
    // The * turns the unique_ptr into the Character it points to.
    return *characters.back();
}

// Updates the whole world
void World::Update(float deltaTime)
{

	// ---- Input ----
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        lastClickPosition = GetMousePosition();   // pixels from the top left corner of the window
        hasBeenClicked = true;
    }

    // Temporary test while R is held down, every character turns clockwise.
    // IsKeyDown is true on every frame the key is held (IsKeyPressed would only be true on the first one).
    if (IsKeyDown(KEY_R))
    {
        const float testTurnSpeed = 2.0f;

        for (const std::unique_ptr<Character>& character : characters)
        {
            // Multiplying by deltaTime turns the speed per second into the angle for this one frame.
            character->SetOrientation(character->GetOrientation() + testTurnSpeed * deltaTime);
        }
    }
}

void World::Draw() const
{
    // Erase the previous frame.
    ClearBackground(backgroundColor);

    // obstacles here later

    // The characters are drawn after the obstacles, so they are always on top of them.
    for (const std::unique_ptr<Character>& character : characters)
    {
        character->Draw();
    }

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

    // How many characters live in the world. size() returns a size_t, %d needs an int, hence the cast.
    DrawText(TextFormat("Characters: %d", static_cast<int>(characters.size())),
        textLeft, firstLineTop, fontSize, GRAY);

    // where the last click happened.
    if (hasBeenClicked)
    {
        DrawText(TextFormat("Last click: x = %.0f, y = %.0f", lastClickPosition.x, lastClickPosition.y),
            textLeft, firstLineTop + lineHeight, fontSize, GRAY);
    }

    // Reminder of the temporary test keys.
    DrawText("Hold R to rotate the characters", textLeft, firstLineTop + 2 * lineHeight, fontSize, GRAY);

    // Frame rate in the top right corner.
    DrawFPS(GetScreenWidth() - 100, firstLineTop);
}
