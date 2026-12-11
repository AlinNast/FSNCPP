// AIController.h : the "mind" of a character. A finite state machine inside it decides what to do,

#pragma once

#include "raylib.h"                     // Vector2
#include "StateMachine/StateMachine.h"  // the generic finite state machine

class Character;   // forward declaration: AIController.cpp and the states include the full class

/// <summary>
/// The states and what moves between them (for now):
///   any state  -- key 1 -->  Run   (target = mouse position)
///   any state  -- key 2 -->  Walk  (target = mouse position)
///   any state  -- key 3 -->  Idle
///   Run        -- character arrived -->  Idle
///   Walk       -- character arrived -->  Idle
/// The key transitions live in HandleTestKeys (they can happen from any state).
/// The "arrived" transitions live inside WalkState and RunState.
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
    /// Runs one frame
    /// Called by the World every frame, before the steering.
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
    /// The state machine, so a state can switch to another state (for example Walk to Idle).
    /// </summary>
    StateMachine<AIController>& GetStateMachine();

    /// <summary>
    /// Name of the current state, shown under the character.
    /// </summary>
    const char* GetCurrentStateName() const;

private:
    /// <summary>
    /// Temporary: keys 1, 2 and 3 choose the next state. Later a decision tree will choose instead.
    /// </summary>
    void HandleTestKeys();

    // The body this mind controls. A reference, because a controller always has exactly one character.
    Character& character;

    // Where Walk and Run send the character.
    Vector2 targetPosition = { 0.0f, 0.0f };

    // The finite state machine that runs for  this controller.
    StateMachine<AIController> stateMachine;
};
