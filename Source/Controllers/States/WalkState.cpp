#include "Controllers/States/WalkState.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"

WalkState* WalkState::Instance()
{
    static WalkState instance;   // created once, shared by every controller (see IdleState.cpp)
    return &instance;
}

void WalkState::Enter(AIController& controller)
{
    // The order is given once, when the state starts. The character's steering does the rest.
    controller.GetCharacter().WalkTo(controller.GetTargetPosition());
}

void WalkState::Execute(AIController& controller, float /*deltaTime*/)
{
    // The walk is over once the body reports that it arrived.
    if (controller.GetCharacter().GetMovementStatus() == MovementStatus::Arrived)
    {
        // Changes the state to the state set to be on arrival
        controller.GetStateMachine().ChangeState(controller.GetStateOnArrival());
    }
}

void WalkState::Exit(AIController& /*controller*/)
{
}

const char* WalkState::GetName() const
{
    return "Walk";
}
