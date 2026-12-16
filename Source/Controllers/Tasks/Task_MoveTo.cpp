#include "Controllers/Tasks/Task_MoveTo.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"   // WalkTo and GetMovementStatus

Task_MoveTo::Task_MoveTo(Vector2 targetLocation)
    : targetLocation(targetLocation)
{
}

NodeResult Task_MoveTo::StartTask(AIController& controller)
{
    Character& character = controller.GetCharacter();

    // Printed so the console shows each step of the tree as it starts.
    TraceLog(LOG_INFO, "AI: %s moves to (%.0f, %.0f)", character.GetName().c_str(), targetLocation.x, targetLocation.y);

    // One order: the character's steering (Arrive) does the walking.
    character.WalkTo(targetLocation);
    return NodeResult::InProgress;
}

NodeResult Task_MoveTo::UpdateTask(AIController& controller, float /*deltaTime*/)
{
    switch (controller.GetCharacter().GetMovementStatus())
    {
    case MovementStatus::Moving:  return NodeResult::InProgress;   // still walking
    case MovementStatus::Arrived: return NodeResult::Succeeded;    // there
    case MovementStatus::Idle:    return NodeResult::Failed;       // StopMoving was called: the walk was cancelled
    }

    // Never reached, but the compiler wants every path to return something.
    return NodeResult::Failed;
}

