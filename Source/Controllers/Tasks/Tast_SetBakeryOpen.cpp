#include "Controllers/Tasks/Task_SetBakeryOpen.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "World/Building.h"

Task_SetBakeryOpen::Task_SetBakeryOpen(Building& bakery, bool shouldBeOpen)
    : bakery(bakery), shouldBeOpen(shouldBeOpen)
{
}

NodeResult Task_SetBakeryOpen::StartTask(AIController& controller)
{
    bakery.SetOpen(shouldBeOpen);

    TraceLog(LOG_INFO, "AI: %s %s the bakery", controller.GetCharacter().GetName().c_str(), shouldBeOpen ? "opens" : "closes");
    return NodeResult::Succeeded;
}
