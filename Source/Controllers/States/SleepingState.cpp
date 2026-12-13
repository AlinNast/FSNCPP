#include "Controllers/States/SleepingState.h"
#include "Controllers/AIController.h"

SleepingState* SleepingState::Instance()
{
    // The singleton
    static SleepingState instance;
    return &instance;
}

void SleepingState::Enter(AIController& /*controller*/)
{
    // Nothing to do
}

void SleepingState::Execute(AIController& /*controller*/, float /*deltaTime*/)
{
    // Nothing to do
}

void SleepingState::Exit(AIController& /*controller*/)
{
}

const char* SleepingState::GetName() const
{
    return "Sleeping";
}
