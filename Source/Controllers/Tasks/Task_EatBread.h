// Task_EatBread.h : behavior tree task that eats a bread
#pragma once

#include "Controllers/BehaviourTree.h"   // TaskNode and NodeResult

class AIController;   // forward declaration: the .cpp includes the full class

/// <summary>
/// The character eats a bread, which fills its hunger to 100. Works for any character, anywhere.
/// </summary>
class Task_EatBread : public TaskNode<AIController>
{
protected:
    NodeResult StartTask(AIController& controller) override;
};
