#include "Controllers/Tasks/Task_AssemblyLineWork.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "World/World.h"   // the world's clock

Task_AssemblyLineWork::Task_AssemblyLineWork(float workMinutes)
    : workMinutes(workMinutes)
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
    // How many game minutes passed since the work started.
    const float workedMinutes = controller.GetCharacter().GetWorld().GetClock().GetTotalMinutes() - workStartTotalMinutes;

    // Done once the work lasted long enough. Until then the character just stays at the assembly line.
    if (workedMinutes >= workMinutes)
    {
        return NodeResult::Succeeded;
    }
    return NodeResult::InProgress;
}