// StateMachine.h : a generic finite state machine, hand written (no library) and reusable for any owner.

#pragma once

#include "StateMachine/State.h"

/// <summary>
/// The whole class is written in this header because it is a template: the compiler needs to see
/// all of the code to create the StateMachine for each owner type (here StateMachine of AIController).
/// </summary>
template <typename OwnerType>
class StateMachine
{
public:
    /// <summary>
    /// Creates a state machine with no current state yet. Call ChangeState to start it.
    /// </summary>
    /// <param name="owner">The object this state machine belongs to. Every state receives it.</param>
    explicit StateMachine(OwnerType& owner)
        : owner(owner)
    {
    }

    /// <summary>
    /// Called every simulation step: first the global state does its job, then the current state.
    /// </summary>
    void Update(float deltaTime)
    {
        if (globalState != nullptr)
        {
            globalState->Execute(owner, deltaTime);
        }

        if (currentState != nullptr)
        {
            currentState->Execute(owner, deltaTime);
        }
    }

    /// <summary>
    /// Sets the global state: a state that runs at every update next to the current state
    /// </summary>
    void SetGlobalState(State<OwnerType>* newGlobalState)
    {
        if (globalState != nullptr)
        {
            globalState->Exit(owner);
        }

        globalState = newGlobalState;

        if (globalState != nullptr)
        {
            globalState->Enter(owner);
        }
    }

    /// <summary>
    /// Leaves the current state (its Exit runs), then starts the new one (its Enter runs).
    /// Changing to the state that is already running also runs Exit then Enter, which restarts it.
    /// </summary>
    void ChangeState(State<OwnerType>* newState)
    {
        if (currentState != nullptr)
        {
            currentState->Exit(owner);
        }

        currentState = newState;

        if (currentState != nullptr)
        {
            currentState->Enter(owner);
        }
    }

    /// <summary>
    /// The state running right now, or nullptr before the first ChangeState.
    /// </summary>
    State<OwnerType>* GetCurrentState() const
    {
        return currentState;
    }

private:
    // Who this state machine belongs to. Passed to Enter, Execute and Exit of every state.
    OwnerType& owner;

    // The state running right now. Not owned: the states are singletons that live for the whole program.
    State<OwnerType>* currentState = nullptr;

    // Runs at every update next to the current state, same as current state
    State<OwnerType>* globalState = nullptr;
};
