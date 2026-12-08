// World.cpp : what the World does every frame (see World.h for the overview).

#include "World/World.h"

World::World()
{
    // The window already exists, so its size is known
    const Vector2 windowCenter = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

    Character& anna = SpawnCharacter("Anna", windowCenter, SKYBLUE);

    // Temporary test for step 3: right at the start, send Anna to the top left area.
    // She starts facing right, so she has to turn around while she speeds up.
    anna.MoveTo({ 200.0f, 150.0f });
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

    // Temporary test keys for step 3, until the AIController takes over in step 4.
    // M sends every character to the mouse, S stops them all.
    if (IsKeyPressed(KEY_M))
    {
        const Vector2 mousePosition = GetMousePosition();
        for (const std::unique_ptr<Character>& character : characters)
        {
            character->MoveTo(mousePosition);
        }
    }
    if (IsKeyPressed(KEY_S))
    {
        for (const std::unique_ptr<Character>& character : characters)
        {
            character->StopMoving();
        }
    }

    // ---- Movement ----
    
    // Compute steering for every character before anybody moved
    std::vector<SteeringOutput> steeringOutputs;
    steeringOutputs.reserve(characters.size());   // make room once, instead of growing the list one by one

    for (const std::unique_ptr<Character>& character : characters)
    {
        steeringOutputs.push_back(character->ComputeSteering()); // the one that actually computes
    }
    // and then apply it
    for (std::size_t index = 0; index < characters.size(); ++index)
    {
        characters[index]->ApplySteering(steeringOutputs[index], deltaTime);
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
    DrawText("M: move to the mouse    S: stop", textLeft, firstLineTop + 2 * lineHeight, fontSize, GRAY);

    // Frame rate in the top right corner.
    DrawFPS(GetScreenWidth() - 100, firstLineTop);
}
