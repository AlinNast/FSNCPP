// Character.h : the Character is the "body" of one person in the town.

#pragma once

#include <string>               // std::string, for the name
#include "raylib.h"             // Vector2 and Color
#include "Steering/Kinematic.h" // position, velocity and orientation
#include "Steering/Steering.h"  // SteeringOutput and the steering functions (Arrive, Brake)

/// <summary>
/// What the character's movement is doing right now.
/// The AIController (step 4) and later the state machine read it, for example to know when it arrived.
/// </summary>
enum class MovementStatus
{
    Idle,      // no destination: at the start, or after StopMoving()
    Moving,    // walking to the destination given to MoveTo()
    Arrived    // reached the destination and stays there
};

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
    /// sticking out of the front so you can see where it faces, its name above it
    /// and its movement status below it. While moving, it also draws where it is going.
    /// Must be called between BeginDrawing() and EndDrawing().
    /// </summary>
    void Draw() const;

    // ---------------- Movement commands (what the AIController will call) ----------------

    /// <summary>
    /// Start walking to destination. The steering (Arrive) speeds up, turns towards it,
    /// slows down near it and stops on it, then the status becomes Arrived.
    /// Calling it again while moving simply changes the destination.
    /// </summary>
    /// <param name="newDestination">Where to go, in pixels from the top left corner of the window.</param>
    void MoveTo(Vector2 newDestination);

    /// <summary>
    /// Forget the destination and brake smoothly to a stop. The status becomes Idle.
    /// </summary>
    void StopMoving();

    /// <summary>
    /// Idle, Moving or Arrived (see MovementStatus above).
    /// </summary>
    MovementStatus GetMovementStatus() const;

    // ---------------- Called by the World every frame ----------------

    /// <summary>
    /// Asks the steering how to accelerate this frame, without moving yet.
    /// The World first asks every character, then calls ApplySteering on each of them,
    /// so they all decide while looking at the same picture of the world.
    /// </summary>
    /// <returns>The acceleration wanted this frame.</returns>
    SteeringOutput ComputeSteering() const;

    /// <summary>
    /// Moves the character by one frame: changes the velocity with the steering, moves the position,
    /// turns to face where it goes, keeps it inside the window and checks if it arrived.
    /// </summary>
    /// <param name="steering">The result of ComputeSteering for this frame.</param>
    /// <param name="deltaTime">Seconds since the previous frame.</param>
    void ApplySteering(const SteeringOutput& steering, float deltaTime);

    // ---------------- Orientation ----------------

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

    // ---------------- Read by the steering functions ----------------

    /// <summary>
    /// Position, velocity and orientation. Read only: only the Character itself changes them.
    /// </summary>
    const Kinematic& GetKinematic() const;

    /// <summary>
    /// The fastest the character can walk, in pixels per second.
    /// </summary>
    float GetMaxSpeed() const;

    /// <summary>
    /// The strongest the character can speed up, slow down or turn, in pixels per second, per second.
    /// </summary>
    float GetMaxAcceleration() const;

private:
    /// <summary>
    /// Turns the character a little towards the direction it moves (at most maxRotationSpeed),
    /// so it never moves sideways or backwards for long and the turn looks smooth.
    /// </summary>
    void TurnToFaceMovement(float deltaTime);

    /// <summary>
    /// Stops the character at the edges of the window, so its whole body always stays visible.
    /// </summary>
    void KeepInsideWindow();

    /// <summary>
    /// Changes the status from Moving to Arrived once the character is close enough to its destination.
    /// </summary>
    void CheckIfArrived();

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

    // ---- Movement settings (the same values as the steering assignment) ----
    float maxSpeed = 200.0f;            // pixels per second
    float maxAcceleration = 400.0f;     // pixels per second, per second
    float maxRotationSpeed = 10.0f;     // radians per second, how fast the body turns to face where it goes
    float minimumFacingSpeed = 1.0f;    // pixels per second, slower than this it stops turning so it does not spin on the spot
    float arrivalRadius = 10.0f;        // pixels, this close to the destination counts as arrived
    float slowDownRadius = 200.0f;      // pixels, this close to the destination it starts slowing down

    // ---- Movement state ----
    MovementStatus movementStatus = MovementStatus::Idle;
    Vector2 destination = { 0.0f, 0.0f };   // where MoveTo() sends it, only used while Moving
};
