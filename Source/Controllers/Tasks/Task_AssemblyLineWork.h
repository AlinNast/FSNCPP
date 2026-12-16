// Task_AssemblyLineWork.h
#pragma once

#include "Controllers/BehaviourTree.h"   // TaskNode and NodeResult

class AIController;   // forward declaration: Task_AssemblyLineWork.cpp includes the full class

/// <summary>
/// The character stays where it is ,works for a number of game minutes, then succeeds.
/// </summary>
class Task_AssemblyLineWork : public TaskNode<AIController>
{
public:
    /// <summary>
    /// Creates the task
    /// </summary>
    /// <param name="workMinutes">How long the work lasts, in game minutes (6 * 60 is six hours).</param>
    explicit Task_AssemblyLineWork(float workMinutes, int hungerCostPerHour, int restCostPerHour);

protected:
    /// <summary>
    /// Remembers when the work started
    /// </summary>
    NodeResult StartTask(AIController& controller) override;

    /// <summary>
    /// InProgress until workMinutes have passed on the world's clock, then Succeeded.
    /// </summary>
    NodeResult UpdateTask(AIController& controller, float deltaTime) override;

private:
    // How long the work lasts, in game minutes. Given when the tree is built.
    float workMinutes;

    // The clock's total minutes when the work started (see GameClock::GetTotalMinutes).
    float workStartTotalMinutes = 0.0;

    int hungerCostPerHour;
    int restCostPerHour;
};

