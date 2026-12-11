#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "Controllers/States/IdleState.h"
#include "Controllers/States/WalkState.h"
#include "Controllers/States/RunState.h"
#include "Controllers/States/DailyScheduleGlobalState.h"

AIController::AIController(Character& controlledCharacter)
    : character(controlledCharacter), stateMachine(*this)   // the state machine needs to know it belongs to this controller
{
    // The daily schedule watches the clock at every update, whatever the current state is.
    stateMachine.SetGlobalState(DailyScheduleGlobalState::Instance());

    // Starts Idle
    stateMachine.ChangeState(IdleState::Instance());
}

void AIController::Update(float deltaTime)
{
    // The global state (daily schedule) runs first, then the current state does its job,
    stateMachine.Update(deltaTime);
}


Character& AIController::GetCharacter()
{
    return character;
}

Vector2 AIController::GetTargetPosition() const
{
    return targetPosition;
}

void AIController::SetTargetPosition(Vector2 newTargetPosition)
{
    targetPosition = newTargetPosition;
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
