// SleepingState.h 

#pragma once

#include "StateMachine/State.h"

class AIController;   // forward declaration: SleepingState.cpp includes the full class

class SleepingState : public State<AIController>
{
public:
    /// <summary>
    /// The one and only SleepingState of the program 
    /// </summary>
    static SleepingState* Instance();

    /// <summary>
    /// Nothing to do: the character is already inside its house (it only gets here from AtHome).
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Nothing
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Nothing to clean up.
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create one except Instance().
    SleepingState() = default;
};
