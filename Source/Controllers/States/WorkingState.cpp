#include "Controllers/States/WorkingState.h"
#include "Controllers/AIController.h"

WorkingState* WorkingState::Instance()
{
    // The singleton
    static WorkingState instance;
    return &instance;
}

void WorkingState::Enter(AIController& controller)
{
    // From the door to a spot inside the workplace.
    controller.WalkInsideDestinationBuilding();
}

void WorkingState::Execute(AIController& /*controller*/, float /*deltaTime*/)
{
    // Nothing to do yet: the daily schedule (the global state) ends the work at 16:00.
}

void WorkingState::Exit(AIController& /*controller*/)
{
}

const char* WorkingState::GetName() const
{
    return "Working";
}
