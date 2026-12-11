// DailyScheduleGlobalState.h : the global state of the AIController. It runs at every update, whatever
// the current state is, and follows the daily schedule: 08:00 run left, 16:00 walk right, 22:00 idle.

#pragma once

#include "StateMachine/State.h"

class AIController;   // forward declaration: DailyScheduleGlobalState.cpp includes the full class

class DailyScheduleGlobalState : public State<AIController>
{
public:
    /// <summary>
    /// The one and only DailyScheduleGlobalState of the program (a singleton, like the other states).
    /// </summary>
    static DailyScheduleGlobalState* Instance();

    /// <summary>
    /// Nothing to do when the schedule starts.
    /// </summary>
    void Enter(AIController& controller) override;

    /// <summary>
    /// Every step: when the clock reaches 08:00, 16:00 or 22:00, switches the current state.
    /// Between those moments it does nothing, so the keys 1, 2 and 3 can still give other orders.
    /// </summary>
    void Execute(AIController& controller, float deltaTime) override;

    /// <summary>
    /// Nothing to clean up.
    /// </summary>
    void Exit(AIController& controller) override;

    const char* GetName() const override;

private:
    // Private constructor: nobody can create one except Instance().
    DailyScheduleGlobalState() = default;
};
