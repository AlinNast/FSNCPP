// IdleState.h : the character stands still and waits for the next order.

#pragma once

#include "StateMachine/State.h"

class AIController;   // forward declaration: IdleState.cpp includes the full class

class IdleState : public State<AIController>
{
public:
    /// <summary>
    /// The one and only IdleState of the program (a singleton, see IdleState.cpp).
    /// </summary>
    static IdleState* Instance();

    /// <summary>
    /// Tells the character to brake to a stop.
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Nothing to do: waits until the controller switches to another state.
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Nothing to clean up.
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create an IdleState except Instance().
    IdleState() = default;
};
