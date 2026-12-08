// Steering.cpp : the steering math, ported from Steering.cpp of the steering assignment.

#include "Steering/Steering.h"
#include "Character/Character.h"   // the full class, to read the position, velocity and limits
#include "raymath.h"               // Vector2Subtract, Vector2Length, Vector2Normalize, Vector2Scale

namespace Steering
{
    SteeringOutput Arrive(const Character& character, Vector2 target,
        float arrivalRadius, float slowDownRadius, float timeToTarget)
    {
        const Kinematic& kinematic = character.GetKinematic();

        // Direction and distance from the character to the target.
        const Vector2 towardsTarget = Vector2Subtract(target, kinematic.position);
        const float distance = Vector2Length(towardsTarget);

        // Seek changes to arriving at a certain distance
        float desiredSpeed = 0.0f;
        if (distance < arrivalRadius)
        {
            desiredSpeed = 0.0f;                          // there already: stand still
        }
        else if (distance > slowDownRadius)
        {
            desiredSpeed = character.GetMaxSpeed();       // far away: full speed
        }
        else
        {
            desiredSpeed = character.GetMaxSpeed() * distance / slowDownRadius;
        }

        //  The velocity 
        Vector2 desiredVelocity = { 0.0f, 0.0f };
        if (distance > 0.0001f)   // normalizing a vector of length 0 would divide by zero
        {
            desiredVelocity = Vector2Scale(Vector2Normalize(towardsTarget), desiredSpeed);
        }

        
        // acceleration = (desired velocity - current velocity) / time
        const Vector2 velocityChange = Vector2Subtract(desiredVelocity, kinematic.velocity);
        const Vector2 acceleration = Vector2Scale(velocityChange, 1.0f / timeToTarget);

        SteeringOutput output;
        output.linearAcceleration = LimitLength(acceleration, character.GetMaxAcceleration());
        return output;
    }

    SteeringOutput Brake(const Character& character)
    {
        // Accelerate against the current velocity. The faster the character goes, the harder it brakes,
        // so the speed fades out smoothly instead of dropping to zero in one frame.
        const float brakingStrength = 4.0f;   // same value as the steering assignment

        SteeringOutput output;
        output.linearAcceleration = LimitLength(
            Vector2Scale(character.GetKinematic().velocity, -brakingStrength),
            character.GetMaxAcceleration());
        return output;
    }

    Vector2 LimitLength(Vector2 vector, float maximumLength)
    {
        if (Vector2Length(vector) > maximumLength)
        {
            // Keep the direction (normalize gives length 1), then scale it to exactly maximumLength.
            return Vector2Scale(Vector2Normalize(vector), maximumLength);
        }
        return vector;
    }
}
