#include "Controllers/States/RunState.h"
#include "Controllers/States/IdleState.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"

RunState* RunState::Instance()
{
    static RunState instance;   // created once, shared by every controller (see IdleState.cpp)
    return &instance;
}

void RunState::Enter(AIController& controller)
{
    // The order is given once, when the state starts. The character's steering does the rest.
    controller.GetCharacter().RunTo(controller.GetTargetPosition());
}

void RunState::Execute(AIController& controller, float /*deltaTime*/)
{
    // The run is over once the body reports that it arrived.
    if (controller.GetCharacter().GetMovementStatus() == MovementStatus::Arrived)
    {
        controller.GetStateMachine().ChangeState(IdleState::Instance());
    }
}

void RunState::Exit(AIController& /*controller*/)
{
}

const char* RunState::GetName() const
{
    return "Run";
}
