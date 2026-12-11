// WalkState.h : the character walks to the target position, then goes back to Idle.

#pragma once

#include "StateMachine/State.h"

class AIController;   // forward declaration: WalkState.cpp includes the full class

class WalkState : public State<AIController>
{
public:
    /// <summary>
    /// The one and only WalkState of the program (a singleton, see IdleState.cpp).
    /// </summary>
    static WalkState* Instance();

    /// <summary>
    /// Tells the character to walk to the controller's target position.
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Every frame: once the character has arrived, switches to Idle.
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Nothing to clean up.
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create a WalkState except Instance().
    WalkState() = default;
};
