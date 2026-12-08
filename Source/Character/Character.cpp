
#include "Character/Character.h"
#include "raymath.h"   // Vector2Add, Vector2Scale, Vector2Rotate
#include <cmath>       // cosf, sinf

// Brings any angle back between -PI and PI, so the orientation never grows forever.
// For example 3 * PI / 2 (three quarters of a turn) becomes -PI / 2, which faces the same way.
// "static" means this helper is only visible inside this file.
static float WrapAngle(float angle)
{
    while (angle > PI)
    {
        angle -= 2.0f * PI;   // remove one full turn
    }
    while (angle < -PI)
    {
        angle += 2.0f * PI;   // add one full turn
    }
    return angle;
}

Character::Character(const std::string& name, Vector2 startPosition, Color bodyColor)
    : name(name), bodyColor(bodyColor)   // copy the parameters into the members with the same names
{
    // The velocity and orientation keep their default values from Kinematic.h: standing still, facing right.
    kinematic.position = startPosition;
}

void Character::SetOrientation(float newOrientation)
{
    kinematic.orientation = WrapAngle(newOrientation);
}

float Character::GetOrientation() const
{
    return kinematic.orientation;
}

Vector2 Character::GetForwardDirection() const
{
    // A point on a circle of radius 1 at this angle is (cos(angle), sin(angle)).
    return { cosf(kinematic.orientation), sinf(kinematic.orientation) };
}

void Character::Draw() const
{
    const Vector2 position = kinematic.position;
    const Vector2 forward = GetForwardDirection();

    // ---- Body: a filled circle with a darker outline ----
    DrawCircleV(position, radius, bodyColor);
    DrawCircleLinesV(position, radius, outlineColor);

    // ---- Nose: a small triangle sticking out of the front of the body ----
    const float noseLength = 8.0f;                 // how far the tip sticks out of the body, in pixels
    const float noseHalfAngle = 35.0f * DEG2RAD;   // half the width of the nose, seen from the centre of the body

    // The tip is straight ahead, a little outside the circle.
    const Vector2 noseTip = Vector2Add(position, Vector2Scale(forward, radius + noseLength));
    const Vector2 noseLeftCorner = Vector2Add(position, Vector2Scale(Vector2Rotate(forward, -noseHalfAngle), radius));
    const Vector2 noseRightCorner = Vector2Add(position, Vector2Scale(Vector2Rotate(forward, noseHalfAngle), radius));

    DrawTriangle(noseTip, noseLeftCorner, noseRightCorner, outlineColor);

    // ---- Name: centred above the body ----
    const int fontSize = 16;
    const int textWidth = MeasureText(name.c_str(), fontSize);   // width of the text in pixels
    const int textLeft = static_cast<int>(position.x) - textWidth / 2;
    const int textTop = static_cast<int>(position.y - radius - noseLength) - fontSize - 4;
    DrawText(name.c_str(), textLeft, textTop, fontSize, outlineColor);
}
