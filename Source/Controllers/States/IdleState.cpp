#include "Controllers/States/IdleState.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"

IdleState* IdleState::Instance()
{
    //The singleton
    static IdleState instance;
    return &instance;
}

void IdleState::Enter(AIController& controller)
{
    // The order is given once, when the state starts.
    controller.GetCharacter().StopMoving();
}

void IdleState::Execute(AIController& /*controller*/, float /*deltaTime*/)
{
    // Nothing to do as idle
}

void IdleState::Exit(AIController& /*controller*/)
{
}

const char* IdleState::GetName() const
{
    return "Idle";
}
