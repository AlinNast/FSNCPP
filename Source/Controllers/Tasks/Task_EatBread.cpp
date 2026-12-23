#include "Controllers/Tasks/Task_EatBread.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"

NodeResult Task_EatBread::StartTask(AIController& controller)
{
    Character& character = controller.GetCharacter();

    // Adding 100 always fills it: ChangeHunger never goes above 100.
    character.ChangeHunger(100);

    TraceLog(LOG_INFO, "AI: %s eats a bread", character.GetName().c_str());
    return NodeResult::Succeeded;
}
