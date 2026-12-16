#include "Controllers/Tasks/Task_AssemblyLineWork.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "World/World.h"   // the world's clock

Task_AssemblyLineWork::Task_AssemblyLineWork(float workMinutes, int hungerCostPerHour, int restCostPerHour)
    : workMinutes(workMinutes), hungerCostPerHour(hungerCostPerHour), restCostPerHour(restCostPerHour)
{
}

NodeResult Task_AssemblyLineWork::StartTask(AIController& controller)
{
    Character& character = controller.GetCharacter();

    // Remember when the work started: UpdateTask compares the clock with it.
    workStartTotalMinutes = character.GetWorld().GetClock().GetTotalMinutes();

    TraceLog(LOG_INFO, "AI: %s works at the assembly line for %.0f minutes", character.GetName().c_str(), workMinutes);
    return NodeResult::InProgress;
}

NodeResult Task_AssemblyLineWork::UpdateTask(AIController& controller, float /*deltaTime*/)
{
    Character& character = controller.GetCharacter();

    const GameClock& clock = character.GetWorld().GetClock();

    if (clock.HasJustStartedNewHour())
    {
        character.ChangeHunger(-hungerCostPerHour);
        character.ChangeRest(-restCostPerHour);
    }

    // How many game minutes passed since the work started.
    const float workedMinutes = controller.GetCharacter().GetWorld().GetClock().GetTotalMinutes() - workStartTotalMinutes;

    // Done once the work lasted long enough. Until then the character just stays at the assembly line.
    if (workedMinutes >= workMinutes)
    {
        return NodeResult::Succeeded;
    }
    return NodeResult::InProgress;
}