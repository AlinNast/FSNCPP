// Task_SetBakeryOpen.h : behavior tree task that opens or closes the bakery
#pragma once

#include "Controllers/BehaviourTree.h"   // TaskNode and NodeResult

class AIController;   // forward declaration: the .cpp includes the full class
class Building;       // forward declaration: the .cpp includes the full class

/// <summary>
/// Opens or closes the bakery, and succeeds straight away.
/// </summary>
class Task_SetBakeryOpen : public TaskNode<AIController>
{
public:
    /// <param name="bakery">The bakery to open or close.</param>
    /// <param name="shouldBeOpen">True to open it, false to close it.</param>
    Task_SetBakeryOpen(Building& bakery, bool shouldBeOpen);

protected:
    NodeResult StartTask(AIController& controller) override;

private:
    Building& bakery;
    bool shouldBeOpen;
};
