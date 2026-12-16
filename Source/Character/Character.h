// Character.h : the Character is the "body" of one person in the town.

#pragma once

#include <memory>               // std::unique_ptr, for the controller
#include <string>               // std::string, for the name
#include "raylib.h"             // Vector2 and Color
#include "Steering/Kinematic.h" // position, velocity and orientation
#include "Steering/Steering.h"  // SteeringOutput and the steering functions (Arrive, Brake)
#include "Data/Schedule.h"    // the daily routine of this character

class AIController;   // forward declaration: the full class is only needed in Character.cpp
class World;          // forward declaration: World.h includes Character.h, so Character.h cannot include World.h

/// <summary>
/// What the character's movement is doing right now.
/// The states of the AIController read it, for example WalkState waits for Arrived.
/// </summary>
enum class MovementStatus
{
    Idle,      // no destination: at the start, or after StopMoving()
    Moving,    // going to the destination given to WalkTo() or RunTo()
    Arrived    // reached the destination and stays there
};

class Character
{
public:
    /// <summary>
    /// Creates a character standing still at startPosition, facing right.
    /// </summary>
    /// <param name="world">The world the character lives in. Through it the character knows the time (and later the other characters).</param>
    /// <param name="name">Shown above the character, and later used in the messages between characters.</param>
    /// <param name="startPosition">Where the centre of the character starts, in pixels.</param>
    /// <param name="bodyColor">Colour of the body circle, so the characters are easy to tell apart.</param>
    Character(const World& world, const std::string& name, Vector2 startPosition, Color bodyColor,
        const Schedule& schedule = Schedule(), int StartingMoney = 0);

    /// <summary>
    /// Destroys the character and its controller.
    /// It is written in Character.cpp, where AIController is fully known,
    /// because deleting the controller (held by a unique_ptr) needs the full class.
    /// </summary>
    ~Character();

    /// <summary>
    /// Draws the character: a filled circle for the body, a small triangle (the "nose")
    /// sticking out of the front so you can see where it faces, its name above it,
    /// and below it the state of its controller and its movement status.
    /// While moving, it also draws where it is going.
    /// Must be called between BeginDrawing() and EndDrawing().
    /// </summary>
    void Draw() const;

    /// <summary>
    /// The mind of this character. The World calls its Update every frame.
    /// </summary>
    AIController& GetController();

    /// <summary>
    /// The world this character lives in. Read only: for example the AI reads the time with GetWorld().GetClock().
    /// </summary>
    const World& GetWorld() const;

    /// <summary>
    /// The name shown above the character. The World also uses it to find the character's home (see World::FindHomeOf).
    /// </summary>
    const std::string& GetName() const;

    /// <summary>
    /// The name of the building where this character works, The World uses it to find the workplace (see World::FindWorkplaceOf).
    /// </summary>
    const std::string& GetWorkplaceName() const;

    /// <summary>
    /// Gives the character a job in the building with this name. is basically assigning with strings
    /// </summary>
    /// <param name="newWorkplaceName">The name of the building</param>
    void SetWorkplaceName(const std::string& newWorkplaceName);

    /// <summary>
    /// When this character works. The decision tree compares it with the world's clock.
    /// </summary>
    const Schedule& GetSchedule() const;

    // ---------------- Needs: hunger and rest ----------------
    /// <summary>
    /// How much money the character has right now.
    /// </summary>
    int GetMoney() const;

    /// <summary>
    /// Gives money to the character, for example its pay after work (see Task_CollectMoney).
    /// </summary>
    /// <param name="amount">How much money to add.</param>
    void AddMoney(int amount);


    /// <summary>
    /// How full the character is: 100 just ate, 0 is starving.
    /// </summary>
    int GetHunger() const;

    /// <summary>
    /// How rested the character is: 100 fully rested, 0 is exhausted.
    /// </summary>
    int GetRest() const;

    /// <summary>
    /// Changes the hunger by this amount, and keeps it between 0 and 100.
    /// </summary>
    /// <param name="amount">How much to add, or to take away when negative.</param>
    void ChangeHunger(int amount);

    /// <summary>
    /// Changes the rest by this amount, and keeps it between 0 and 100.
    /// </summary>
    /// <param name="amount">How much to add, or to take away when negative.</param>
    void ChangeRest(int amount);

    /// <summary>
    /// Called by the World once per game hour to decrese hunger and rest, tasks use something else
    /// </summary>
    void OnHourPassed();

    // ---------------- Movement commands  ----------------

    /// <summary>
    /// Start walking (walkSpeed) to the destination. The steering (Arrive) speeds up, turns towards it,
    /// slows down near it and stops on it, then the status becomes Arrived.
    /// Calling it again while moving simply changes the destination and the speed.
    /// </summary>
    /// <param name="newDestination">Where to go, in pixels from the top left corner of the window.</param>
    void WalkTo(Vector2 newDestination);

    /// <summary>
    /// Same as WalkTo, but at runSpeed.
    /// </summary>
    /// <param name="newDestination">Where to go, in pixels from the top left corner of the window.</param>
    void RunTo(Vector2 newDestination);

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
    /// The speed the character aims for right now, in pixels per second:
    /// walkSpeed after WalkTo, runSpeed after RunTo. Arrive uses it as its top speed.
    /// </summary>
    float GetMaxSpeed() const;

    /// <summary>
    /// The strongest the character can speed up, slow down or turn, in pixels per second, per second.
    /// </summary>
    float GetMaxAcceleration() const;

private:
    /// <summary>
    /// What WalkTo and RunTo share: remember the destination and the speed, and set the status to Moving.
    /// </summary>
    void StartMovingTo(Vector2 newDestination, float speed);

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

    // The world this character lives in. A reference, because a character always lives in exactly one world.
    const World& world;

    // Shown above the character.
    std::string name;

    // The name of the building where the character works. Empty means no job.
    std::string workplaceName;

    // Position, velocity and orientation (see Steering/Kinematic.h).
    Kinematic kinematic;

    // Size of the body circle in pixels. Later also used for collisions and avoidance.
    float radius = 5.0f;

    // Fill colour of the body circle, chosen when the character is created.
    Color bodyColor;

    // Colour of the body outline, the nose and the name.
    Color outlineColor = DARKGRAY;

    // ---- Movement settings ----
    float walkSpeed = 100.0f;           // pixels per second when walking
    float runSpeed = 220.0f;            // pixels per second when running, also the fastest the body can ever go
    float maxAcceleration = 400.0f;     // pixels per second, per second
    float maxRotationSpeed = 10.0f;     // radians per second, how fast the body turns to face where it goes
    float minimumFacingSpeed = 1.0f;    // pixels per second, slower than this it stops turning so it does not spin on the spot
    float arrivalRadius = 10.0f;        // pixels, this close to the destination counts as arrived
    float slowDownRadius = 100.0f;      // pixels, this close to the destination it starts slowing down

    // ---- Movement state ----
    MovementStatus movementStatus = MovementStatus::Idle;
    Vector2 destination = { 0.0f, 0.0f };   // where WalkTo() or RunTo() sends it, only used while Moving
    float maxSpeed = 100.0f;                // the speed it aims for right now: walkSpeed or runSpeed

    // Characters personal shedule
    Schedule schedule;

    // ---- Mind ----
    // The controller that gives this body its orders. The character owns it,
    // so it is deleted together with the character.
    std::unique_ptr<AIController> controller;

    // ---- Needs: 0 is the worst, 100 the best ----
    static constexpr int minimumNeedValue = 0;
    static constexpr int maximumNeedValue = 100;

    int money = 0;                      // How much money the character has
    int hunger = maximumNeedValue;   // starts full
    int rest = maximumNeedValue;     // starts fully rested
    int hungerDecreasePerHour = 2;   // how much hunger goes down every game hour, whatever the character does
    int restDecreasePerHour = 2;     // how much rest goes down every game hour, whatever the character does
};
