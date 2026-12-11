// AIController.h : the "mind" of a character. A finite state machine inside it decides what to do,

#pragma once

#include "raylib.h"                     // Vector2
#include "StateMachine/StateMachine.h"  // the generic finite state machine

class Character;   // forward declaration: AIController.cpp and the states include the full class

/// <summary>
/// The states and what moves between them (for now):
///   any state  -- clock reaches 08:00 -->  Run   (target = left side)
///   any state  -- clock reaches 16:00 -->  Walk  (target = right side)
///   any state  -- clock reaches 22:00 -->  Idle  (until 08:00)

///   Run        -- character arrived -->  Idle
///   Walk       -- character arrived -->  Idle
/// The clock transitions live in DailyScheduleGlobalState (the global state of the state machine).
/// </summary>
class AIController
{
public:
    /// <summary>
    /// Creates the mind of one character and starts
    /// </summary>
    /// <param name="controlledCharacter">The body this mind gives orders to.</param>
    explicit AIController(Character& controlledCharacter);

    /// <summary>
    /// Runs one simulation step of the state machine: the global state (daily schedule), then the current state.
    /// Called by the World at every step, before the steering (several times per frame when time runs faster).
    /// </summary>
    void Update(float deltaTime);

    /// <summary>
    /// The character this controller gives orders to. Used by the states.
    /// </summary>
    Character& GetCharacter();

    /// <summary>
    /// Where the character was told to go
    /// </summary>
    Vector2 GetTargetPosition() const;

    /// <summary>
    /// Changes where Walk and Run will send the character. Set it before changing to one of those states.
    /// </summary>
    void SetTargetPosition(Vector2 newTargetPosition);

    /// <summary>
    /// The state machine, so a state can switch to another state (for example Walk to Idle).
    /// </summary>
    StateMachine<AIController>& GetStateMachine();

    /// <summary>
    /// Name of the current state, shown under the character.
    /// </summary>
    const char* GetCurrentStateName() const;

private:
    // The body this mind controls. 
    Character& character;

    // Where Walk and Run send the character.
    Vector2 targetPosition = { 0.0f, 0.0f };

    // The finite state machine that runs for  this controller.
    StateMachine<AIController> stateMachine;
};
