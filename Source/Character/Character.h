// Character.h : the Character is the "body" of one person in the town.

#pragma once

#include <string>               // std::string, for the name
#include "raylib.h"             // Vector2 and Color
#include "Steering/Kinematic.h" // position, velocity and orientation

class Character
{
public:
    /// <summary>
    /// Creates a character standing still at startPosition, facing right.
    /// </summary>
    /// <param name="name">Shown above the character, and later used in the messages between characters.</param>
    /// <param name="startPosition">Where the centre of the character starts, in pixels.</param>
    /// <param name="bodyColor">Colour of the body circle, so the characters are easy to tell apart.</param>
    Character(const std::string& name, Vector2 startPosition, Color bodyColor);

    /// <summary>
    /// Draws the character: a filled circle for the body, a small triangle (the "nose")
    /// sticking out of the front so you can see where it faces, and its name above it.
    /// Must be called between BeginDrawing() and EndDrawing().
    /// </summary>
    void Draw() const;

    /// <summary>
    /// Turns the character to face the given angle straight away.
    /// The angle is wrapped back between -PI and PI, so adding to it forever is safe.
    /// </summary>
    /// <param name="newOrientation">Radians. 0 faces right, a bigger angle turns clockwise on screen.</param>
    void SetOrientation(float newOrientation);

    /// <summary>
    /// Which way the character faces, in radians between -PI and PI (0 faces right).
    /// </summary>
    float GetOrientation() const;

    /// <summary>
    /// The direction the character faces, as a vector of length 1.
    /// For example (1, 0) when facing right and (0, 1) when facing down.
    /// </summary>
    Vector2 GetForwardDirection() const;

private:
    // Shown above the character.
    std::string name;

    // Position, velocity and orientation (see Steering/Kinematic.h).
    Kinematic kinematic;

    // Size of the body circle in pixels. Later also used for collisions and avoidance.
    float radius = 15.0f;

    // Fill colour of the body circle, chosen when the character is created.
    Color bodyColor;

    // Colour of the body outline, the nose and the name.
    Color outlineColor = DARKGRAY;
};
