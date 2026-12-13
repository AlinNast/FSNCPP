#include "Controllers/States/AtHomeState.h"
#include "Controllers/AIController.h"

AtHomeState* AtHomeState::Instance()
{
    // The singleton
    static AtHomeState instance;
    return &instance;
}

void AtHomeState::Enter(AIController& controller)
{
    // From the door to a spot inside the house.
    controller.WalkInsideDestinationBuilding();
}

void AtHomeState::Execute(AIController& /*controller*/, float /*deltaTime*/)
{
    // Nothing to do yet: the daily schedule (the global state) sends the character to bed at 22:00.
}

void AtHomeState::Exit(AIController& /*controller*/)
{
}

const char* AtHomeState::GetName() const
{
    return "AtHome";
}
