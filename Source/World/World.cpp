// World.cpp : what the World does every frame (see World.h for the overview).

#include "World/World.h"
#include "Controllers/AIController.h"   // to run every character's controller
#include <algorithm>                    // std::min

World::World()
{
    // The window already exists, so its size is known
    const Vector2 windowCenter = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

    SpawnCharacter("Anna", windowCenter, SKYBLUE);
}

Character& World::SpawnCharacter(const std::string& name, Vector2 position, Color bodyColor)
{
    // std::make_unique creates the Character and wraps it in a unique_ptr,
    // *this is the World itself: every character knows the world it lives in.
    characters.push_back(std::make_unique<Character>(*this, name, position, bodyColor));

    // back() is the last element of the list, which is the character we just added.
    // The * turns the unique_ptr into the Character it points to.
    return *characters.back();
}

// Updates the whole world
void World::Update(float deltaTime)
{

	// ---- Input ----

    // Speed of time: 0 doubles it, 9 halves it (the clock keeps it between x1 and x8).
    if (IsKeyPressed(KEY_ZERO))
    {
        clock.SpeedUp();
    }
    if (IsKeyPressed(KEY_NINE))
    {
        clock.SlowDown();
    }

   

    // ---- Simulation ----
    // thep the time, if a fare took too long its stepTime is limited to 0.1 seconds
    const float stepTime = std::min(deltaTime, 0.1f);

    // Faster time = more steps per frame: at x4 the clock, the AI and the movement all run 4 times
    // per frame, so the whole world speeds up together. Several normal steps instead of one 4 times
    // longer step keeps the steering accurate (one big step would overshoot the destination).
    for (int step = 0; step < clock.GetSpeedMultiplier(); ++step)
    {
        SimulateStep(stepTime);
    }
}

// the whole updates are moved in here so time simulation can happen separate of the render
void World::SimulateStep(float deltaTime)
{
    // ---- Time ----
    clock.Advance(deltaTime);

    // ---- AI ----
    // Every controller runs its state machine first. A state may give its character a new order
    for (const std::unique_ptr<Character>& character : characters)
    {
        character->GetController().Update(deltaTime);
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

    // The clock and the debug text are drawn last so they stay on top of everything else.
    DrawClock();
    DrawDebugInformation();
}

const GameClock& World::GetClock() const
{
    return clock;
}

void World::DrawClock() const
{
    const int rightMargin = 10;   // pixels between the text and the right edge of the window

    // day and time in 24 hour format. %02d writes at least 2 digits, so 7:05 shows as 07:05.
    const char* timeText = TextFormat("Day %d   %02d:%02d", clock.GetDay(), clock.GetHour(), clock.GetMinute());
    const int timeFontSize = 30;
    const int timeLeft = GetScreenWidth() - MeasureText(timeText, timeFontSize) - rightMargin;   // right aligned
    DrawText(timeText, timeLeft, 10, timeFontSize, DARKGRAY);

    // the speed of time and its keys.
    const char* speedText = TextFormat("Speed x%d   (9 slower, 0 faster)", clock.GetSpeedMultiplier());
    const int speedFontSize = 20;
    const int speedLeft = GetScreenWidth() - MeasureText(speedText, speedFontSize) - rightMargin;
    DrawText(speedText, speedLeft, 45, speedFontSize, GRAY);
}

void World::DrawDebugInformation() const
{
    // Layout shared by every line of text.
    const int textLeft = 10;      // pixels from the left edge of the window
    const int firstLineTop = 10;  // pixels from the top edge of the window
    const int lineHeight = 30;    // vertical distance between two lines of text
    const int fontSize = 20;

   

    // Frame rate in the top right corner, under the clock.
    DrawFPS(GetScreenWidth() - 100, 80);
}
