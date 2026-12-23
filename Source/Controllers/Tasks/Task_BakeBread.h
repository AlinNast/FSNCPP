// Task_BakeBread.h : behavior tree task that bakes until somebody calls
#pragma once

#include "Controllers/BehaviourTree.h"   // TaskNode and NodeResult

class AIController;   // forward declaration: the .cpp includes the full class

/// <summary>
/// The character bakes until a customer calls. Then it answers the call and succeeds.
/// </summary>
class Task_BakeBread : public TaskNode<AIController>
{
protected:
    NodeResult StartTask(AIController& controller) override;
    NodeResult UpdateTask(AIController& controller, float deltaTime) override;
};
