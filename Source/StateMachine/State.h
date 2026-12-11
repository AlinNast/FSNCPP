// State.h : one state of a finite state machine. 

#pragma once

/// <summary>
/// Base class of every state. 
/// The state machine calls Enter once when the state starts, Execute every frame while it is
/// the current state, and Exit once when it ends.
/// OwnerType is the class that owns the state machine (for now the AIController).
/// </summary>
template <typename OwnerType>
class State
{
public:
    // Virtual destructor: deleting a state through a State pointer also runs the destructor of the real state class.
    virtual ~State() = default;

    // "= 0" makes a function pure virtual: every state class must write its own version of it.

    /// <summary>
    /// Called once, when the state machine switches to this state. Usually gives the owner its first order.
    /// </summary>
    virtual void Enter(OwnerType& owner) = 0;

    /// <summary>
    /// Called every frame while this is the current state. Usually checks if it is time to change state.
    /// </summary>
    virtual void Execute(OwnerType& owner, float deltaTime) = 0;

    /// <summary>
    /// Called once, when the state machine leaves this state. Cleans up if needed.
    /// </summary>
    virtual void Exit(OwnerType& owner) = 0;

    /// <summary>
    /// Name of the state, shown on screen for debugging.
    /// </summary>
    virtual const char* GetName() const = 0;
};
