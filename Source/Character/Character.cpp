
#include "Character/Character.h"
#include "Controllers/AIController.h"   // the full class, needed to create and delete the controller
#include "raymath.h"   // Vector2Add, Vector2Scale, Vector2Rotate, Vector2Length, Vector2Distance
#include <algorithm>   // std::clamp
#include <cmath>       // cosf, sinf, atan2f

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

// Turns a MovementStatus into text, to show it for debug
static const char* MovementStatusToText(MovementStatus status)
{
    switch (status)
    {
    case MovementStatus::Idle:    return "Idle";
    case MovementStatus::Moving:  return "Moving";
    case MovementStatus::Arrived: return "Arrived";
    }
    return "Unknown";   // never reached, but the compiler wants every path to return something
}

// Draws a text centred left to right on centerX, with its top at top.
// "static" means this helper is only visible inside this file.
static void DrawTextCentered(const char* text, float centerX, int top, int fontSize, Color color)
{
    const int textWidth = MeasureText(text, fontSize);   // width of the text in pixels
    DrawText(text, static_cast<int>(centerX) - textWidth / 2, top, fontSize, color);
}

Character::Character(const World& world, const std::string& name, Vector2 startPosition, Color bodyColor, const Schedule& schedule, int startingMoney)
    : world(world), name(name), bodyColor(bodyColor), schedule(schedule), money(startingMoney)   // copy the parameters into the members with the same names
{
    // The velocity and orientation keep their default values from Kinematic.h: standing still, facing right.
    kinematic.position = startPosition;

    
    controller = std::make_unique<AIController>(*this);
}

// Deconstrucotr
Character::~Character() = default;

AIController& Character::GetController()
{
    return *controller;
}

const World& Character::GetWorld() const
{
    return world;
}

const std::string& Character::GetName() const
{
    return name;
}

const std::string& Character::GetWorkplaceName() const
{
    return workplaceName;
}

void Character::SetWorkplaceName(const std::string& newWorkplaceName)
{
    workplaceName = newWorkplaceName;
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

const Kinematic& Character::GetKinematic() const
{
    return kinematic;
}

float Character::GetMaxSpeed() const
{
    return maxSpeed;
}

float Character::GetMaxAcceleration() const
{
    return maxAcceleration;
}

const Schedule& Character::GetSchedule() const
{
    return schedule;
}

// ---------------- Needs ----------------

int Character::GetMoney() const
{
    return money;
}


void Character::AddMoney(int amount)
{
    money += amount;
}

int Character::GetHunger() const
{
    return hunger;
}

int Character::GetRest() const
{
    return rest;
}

void Character::ChangeHunger(int amount)
{
    // std::clamp keeps the result between the minimum and the maximum: never below 0, never above 100.
    hunger = std::clamp(hunger + amount, minimumNeedValue, maximumNeedValue);
}

void Character::ChangeRest(int amount)
{
    rest = std::clamp(rest + amount, minimumNeedValue, maximumNeedValue);
}

void Character::OnHourPassed()
{
    // The steady decrease of every hour, whatever the character is doing.
    ChangeHunger(-hungerDecreasePerHour);
    ChangeRest(-restDecreasePerHour);
}

// ---------------- Movement commands ----------------

void Character::WalkTo(Vector2 newDestination)
{
    StartMovingTo(newDestination, walkSpeed);
}

void Character::RunTo(Vector2 newDestination)
{
    StartMovingTo(newDestination, runSpeed);
}

void Character::StartMovingTo(Vector2 newDestination, float speed)
{
    // the destination is clamped so it doesetn get get stuck to the edge
    destination.x = std::clamp(newDestination.x, radius, static_cast<float>(GetScreenWidth()) - radius);
    destination.y = std::clamp(newDestination.y, radius, static_cast<float>(GetScreenHeight()) - radius);

    // The top speed Arrive aims for, walking or running.
    maxSpeed = speed;

    movementStatus = MovementStatus::Moving;
}

void Character::StopMoving()
{
    movementStatus = MovementStatus::Idle;
}

MovementStatus Character::GetMovementStatus() const
{
    return movementStatus;
}

// ---------------- Every frame ----------------

// called by update in World
SteeringOutput Character::ComputeSteering() const
{
    // Status moving set by MoveTo when recieving a command  
    if (movementStatus == MovementStatus::Moving)
    {
        return Steering::Arrive(*this, destination, arrivalRadius, slowDownRadius);
    }

    // Idle or Arrived: brake until standing still.
    return Steering::Brake(*this);
}

// also called by update after it has been computed
void Character::ApplySteering(const SteeringOutput& steering, float deltaTime)
{
    

    // Move with the current velocity: new position = position + velocity * time.
    kinematic.position = Vector2Add(kinematic.position, Vector2Scale(kinematic.velocity, deltaTime));

    // Change the velocity with the steering: new velocity = velocity + acceleration * time.
    kinematic.velocity = Vector2Add(kinematic.velocity, Vector2Scale(steering.linearAcceleration, deltaTime));

	// Speed change between walking and running is instant, so the velocity is clamped to the current maxSpeed.
    kinematic.velocity = Steering::LimitLength(kinematic.velocity, runSpeed);

    // Face where it is going.
    TurnToFaceMovement(deltaTime);

    // Stay inside the window (replaces the wrap around the screen from the steering assignment).
    KeepInsideWindow();

    // Close enough changes to breaking
    CheckIfArrived();
}

void Character::TurnToFaceMovement(float deltaTime)
{
    // Standing still, or almost: keep facing the same way.
    if (Vector2Length(kinematic.velocity) <= minimumFacingSpeed)
    {
        return;
    }

    // atan2 turns a direction (x, y) into an angle, here the angle the character is moving at.
    const float movementAngle = atan2f(kinematic.velocity.y, kinematic.velocity.x);

    // How much it still has to turn, the short way round (always between -PI and PI).
    float turnNeeded = WrapAngle(movementAngle - kinematic.orientation);

    // Turn at most maxRotationSpeed * deltaTime this frame, so the turn is smooth instead of instant.
    const float maximumTurnThisFrame = maxRotationSpeed * deltaTime;
    turnNeeded = std::clamp(turnNeeded, -maximumTurnThisFrame, maximumTurnThisFrame);

    SetOrientation(kinematic.orientation + turnNeeded);
}

void Character::KeepInsideWindow()
{
    // The centre must stay at least one radius away from every edge, so the whole body is visible.
    const float leftLimit = radius;
    const float topLimit = radius;
    const float rightLimit = static_cast<float>(GetScreenWidth()) - radius;
    const float bottomLimit = static_cast<float>(GetScreenHeight()) - radius;

    // At an edge: put the character back on the edge and cancel only the part of the velocity
    // that pushes into the edge, so it can still slide along it.
    if (kinematic.position.x < leftLimit)
    {
        kinematic.position.x = leftLimit;
        if (kinematic.velocity.x < 0.0f) kinematic.velocity.x = 0.0f;
    }
    if (kinematic.position.x > rightLimit)
    {
        kinematic.position.x = rightLimit;
        if (kinematic.velocity.x > 0.0f) kinematic.velocity.x = 0.0f;
    }
    if (kinematic.position.y < topLimit)
    {
        kinematic.position.y = topLimit;
        if (kinematic.velocity.y < 0.0f) kinematic.velocity.y = 0.0f;
    }
    if (kinematic.position.y > bottomLimit)
    {
        kinematic.position.y = bottomLimit;
        if (kinematic.velocity.y > 0.0f) kinematic.velocity.y = 0.0f;
    }
}

void Character::CheckIfArrived()
{
    if (movementStatus != MovementStatus::Moving)
    {
        return;
    }

    // Inside the arrival radius, Arrive already wants to stand still, so this is where it counts as arrived.
    // From now on ComputeSteering brakes, and the little speed left fades out.
    if (Vector2Distance(kinematic.position, destination) <= arrivalRadius)
    {
        movementStatus = MovementStatus::Arrived;
    }
}

// ---------------- Drawing ----------------

void Character::Draw() const
{
    const Vector2 position = kinematic.position;
    const Vector2 forward = GetForwardDirection();

    // ---- Destination: only while moving, drawn first so the body stays on top of it ----
    if (movementStatus == MovementStatus::Moving)
    {
        DrawLineV(position, destination, Fade(outlineColor, 0.3f));                // the way it is heading
        DrawCircleLinesV(destination, slowDownRadius, Fade(outlineColor, 0.15f));   // where it starts slowing down
        DrawCircleV(destination, 5.0f, bodyColor);                                  // the destination itself
    }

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

    // ---- Below the body: the state of the mind (controller), then the status of the body (movement) ----
    const char* statusText = TextFormat("%s (%s)", controller->GetCurrentStateName(), MovementStatusToText(movementStatus));
    const int statusFontSize = 12;
    const int statusWidth = MeasureText(statusText, statusFontSize);
    const int statusLeft = static_cast<int>(position.x) - statusWidth / 2;
    const int statusTop = static_cast<int>(position.y + radius + noseLength) + 2;
    DrawText(statusText, statusLeft, statusTop, statusFontSize, GRAY);

    // ---- Below the status: the needs and the money, one line each ----
    const int lineHeight = statusFontSize + 2;   // from the top of one line to the top of the next, in pixels
    DrawTextCentered(TextFormat("Hunger: %d", hunger), position.x, statusTop + lineHeight, statusFontSize, GRAY);
    DrawTextCentered(TextFormat("Rest: %d", rest), position.x, statusTop + 2 * lineHeight, statusFontSize, GRAY);
    DrawTextCentered(TextFormat("Money: %d", money), position.x, statusTop + 3 * lineHeight, statusFontSize, GRAY);
}
