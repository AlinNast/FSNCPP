#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "Controllers/States/IdleState.h"
#include "Controllers/States/WalkState.h"
#include "Controllers/States/RunState.h"

AIController::AIController(Character& controlledCharacter)
    : character(controlledCharacter), stateMachine(*this)   // the state machine needs to know it belongs to this controller
{
    // Starts Idle
    stateMachine.ChangeState(IdleState::Instance());
}

void AIController::Update(float deltaTime)
{
    // Temporary: the keys can switch to another state (this is where the decision tree will go later).
    HandleTestKeys();

    // The current state does its job, for example Walk checks if the character has arrived.
    stateMachine.Update(deltaTime);
}

void AIController::HandleTestKeys()
{
    // Pressing the key of the state that is already running restarts it with the new mouse position,
    // because ChangeState always runs Exit and then Enter, even for the same state.
    if (IsKeyPressed(KEY_ONE))
    {
        targetPosition = GetMousePosition();
        stateMachine.ChangeState(RunState::Instance());
    }
    else if (IsKeyPressed(KEY_TWO))
    {
        targetPosition = GetMousePosition();
        stateMachine.ChangeState(WalkState::Instance());
    }
    else if (IsKeyPressed(KEY_THREE))
    {
        stateMachine.ChangeState(IdleState::Instance());
    }
}

Character& AIController::GetCharacter()
{
    return character;
}

Vector2 AIController::GetTargetPosition() const
{
    return targetPosition;
}

StateMachine<AIController>& AIController::GetStateMachine()
{
    return stateMachine;
}

const char* AIController::GetCurrentStateName() const
{
    const State<AIController>* currentState = stateMachine.GetCurrentState();

    // nullptr only before the first ChangeState, which the constructor already did, but better safe than crashing.
    if (currentState == nullptr)
    {
        return "None";
    }
    return currentState->GetName();
}
