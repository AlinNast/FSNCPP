// WorkingState.h : the character is at its workplace (factory or restaurant) and works there.

#pragma once

#include "StateMachine/State.h"

class AIController;   // forward declaration: WorkingState.cpp includes the full class

class WorkingState : public State<AIController>
{
public:
    /// <summary>
    /// The one and only WorkingState of the program (a singleton, like the other states).
    /// </summary>
    static WorkingState* Instance();

    /// <summary>
    /// The character has just arrived at the door of its workplace: it walks in, to its own spot inside.
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Nothing yet: the character stays at its spot until the schedule sends it home at 16:00.
    /// Later this is where the work happens (earning money, getting tired...).
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Nothing to clean up.
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create one except Instance().
    WorkingState() = default;
};
