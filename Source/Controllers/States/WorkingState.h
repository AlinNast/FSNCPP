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
    /// Build the BT of the working state, and starts it
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Updates the BT once per turn
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Stops and deletes the behavior tree,
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create one except Instance().
    WorkingState() = default;
};
