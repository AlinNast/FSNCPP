// World.h : the World owns, updates and draws everything that exists in the game.

#pragma once

#include <memory>                   // std::unique_ptr
#include <string>                   // std::string
#include <vector>                   // std::vector
#include "raylib.h"                 // Vector2 (a 2D position) and Color
#include "Character/Character.h"    // the characters that live in the world
#include "Core/GameClock.h"         // the time of the world
#include "World/Building.h"         // the buildings of the town (factory and houses)

class World
{
public:
    /// <summary>
    /// Creates the world and the characters it starts with.
    /// Needs the window to exist already (main creates the World after InitWindow),
    /// because it places the first character in the middle of the window.
    /// </summary>
    World();

    /// <summary>
    /// Creates a new character, adds it to the world and returns it.
    /// The World owns the character: it is deleted together with the World.
    /// </summary>
    /// <param name="name">Shown above the character.</param>
    /// <param name="position">Where the centre of the character starts, in pixels.</param>
    /// <param name="bodyColor">Colour of the body circle.</param>
    /// <returns>The new character, so the caller can change it right away if needed.</returns>
    Character& SpawnCharacter(const std::string& name, Vector2 position, Color bodyColor);

    /// <summary>
    /// Moves everything in the world forward by one frame: reads the keys, then runs one simulation step
    /// per speed level (x1 = 1 step, x8 = 8 steps), so faster time makes everything happen faster.
    /// Called once per frame by the game loop in Main.cpp, before Draw.
    /// </summary>
    /// <param name="deltaTime">Seconds since the previous frame (about 0.016 at 60 frames per second).</param>
    void Update(float deltaTime);

    /// <summary>
    /// Draws everything in the world.
    /// Must be called between BeginDrawing() and EndDrawing().
    /// </summary>
    void Draw() const;

    /// <summary>
    /// The time of the world. Everyone reads it from here, for example the characters' AI.
    /// </summary>
    const GameClock& GetClock() const;

private:
    /// <summary>
    /// One simulation step: the clock moves forward, every AI decides, then every character moves.
    /// </summary>
    /// <param name="deltaTime">Real seconds this step stands for (one frame time).</param>
    void SimulateStep(float deltaTime);

    /// <summary>
    /// Builds the town, called once by the constructor
    /// </summary>
    void CreateBuildings();

    /// <summary>
    /// Draws the clock in the top right corner: day, time and speed.
    /// </summary>
    void DrawClock() const;

    /// <summary>
    /// Draws the helper text: number of characters, last click position, test keys, schedule and frame rate.
    /// </summary>
    void DrawDebugInformation() const;

    // The time of the world. Starts on day 1 at 07:55, five minutes before the first event of the schedule.
    GameClock clock{ 7, 55 };

    // Every character in the world.
    // Each one is held by a unique_ptr, which means the World owns it and deletes it automatically.
    // The characters themselves never move in memory when the list grows, so later the
    // controllers and the steering can safely keep a pointer to a character.
    std::vector<std::unique_ptr<Character>> characters;

    // Every building in the world 
    std::vector<Building> buildings;

    // Colour used to erase the screen at the start of every frame.
    Color backgroundColor = RAYWHITE;

    // False until the first click, so the debug text can say "none yet" instead of showing (0, 0).
    bool hasBeenClicked = false;
};
