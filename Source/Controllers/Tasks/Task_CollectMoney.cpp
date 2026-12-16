#include "Controllers/Tasks/Task_CollectMoney.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"   // AddMoney and GetMoney

Task_CollectMoney::Task_CollectMoney(int amount)
    : amount(amount)
{
}

NodeResult Task_CollectMoney::StartTask(AIController& controller)
{
    Character& character = controller.GetCharacter();
    character.AddMoney(amount);

    TraceLog(LOG_INFO, "AI: %s collects %d money and now has %d", character.GetName().c_str(), amount, character.GetMoney());

    // Done straight away: the Sequence goes on with the next task in this same update.
    return NodeResult::Succeeded;

}

