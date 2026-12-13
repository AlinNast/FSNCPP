// AtHomeState.h : the character is in its own house, awake, after work.

#pragma once

#include "StateMachine/State.h"

class AIController;   // forward declaration: AtHomeState.cpp includes the full class

class AtHomeState : public State<AIController>
{
public:
    /// <summary>
    /// The one and only AtHomeState of the program (a singleton, like the other states).
    /// </summary>
    static AtHomeState* Instance();

    /// <summary>
    /// Enter the house after arriving
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Nothing yet:
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Nothing to clean up.
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create one except Instance().
    AtHomeState() = default;
};
