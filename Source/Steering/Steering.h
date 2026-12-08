// Steering.h : the steering math from the steering assignment, ported to work on a Character.

#pragma once

#include "raylib.h"   // Vector2

// Forward declaration: this file only needs to know that Character exists.
// Steering.cpp includes the full Character class to read its position, velocity and limits.
class Character;

/// <summary>
/// The answer of a steering function: how the character should accelerate during this frame.
/// The steering assignment also had an angular acceleration here. It was left out because
/// the character always turns to face the way it moves, so nothing used it.
/// </summary>
struct SteeringOutput
{
    Vector2 linearAcceleration = { 0.0f, 0.0f };   // pixels per second, per second
};

// A namespace groups the steering functions under one name, so they are called Steering::Arrive(...).
// None of these functions move the character: they only answer "how should it accelerate?".
// Character::ApplySteering is the only place that really moves it.
namespace Steering
{
    /// <summary>
    /// Go to the target and stop on it.
    /// Far away it drives at full speed, inside slowDownRadius it slows down
    /// (slower and slower the closer it gets), and inside arrivalRadius it wants to stand still.
    /// </summary>
    /// <param name="character">The character being steered.</param>
    /// <param name="target">Where to go, in pixels.</param>
    /// <param name="arrivalRadius">Closer than this (pixels) counts as being there: the wanted speed is 0.</param>
    /// <param name="slowDownRadius">Closer than this (pixels) the character starts slowing down.</param>
    /// <param name="timeToTarget">How many seconds it should take to reach the wanted velocity. Smaller reacts faster.</param>
    SteeringOutput Arrive(const Character& character, Vector2 target,
        float arrivalRadius, float slowDownRadius, float timeToTarget = 0.1f);

    /// <summary>
    /// Slow down smoothly until standing still.
    /// </summary>
    SteeringOutput Brake(const Character& character);

    /// <summary>
    /// Returns the same vector, made shorter if it is longer than maximumLength.
    /// Used to cap accelerations at maxAcceleration and velocities at maxSpeed.
    /// </summary>
    Vector2 LimitLength(Vector2 vector, float maximumLength);
}
