#include "Controllers/Tasks/Task_BakeBread.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"

NodeResult Task_BakeBread::StartTask(AIController& controller)
{
    TraceLog(LOG_INFO, "AI: %s bakes bread", controller.GetCharacter().GetName().c_str());
    return NodeResult::InProgress;
}

NodeResult Task_BakeBread::UpdateTask(AIController& controller, float /*deltaTime*/)
{
    // Nobody called: keep baking.
    if (!controller.IsCalled())
    {
        return NodeResult::InProgress;
    }

    // A customer called. The call is answered now, so it is not used a second time.
    controller.SetCalled(false);
    return NodeResult::Succeeded;
}

