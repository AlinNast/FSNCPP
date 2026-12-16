// Task_CollectMoney.h 
#pragma once

#include "Controllers/BehaviourTree.h"   // TaskNode and NodeResult

class AIController;   // forward declaration: Task_CollectMoney.cpp includes the full class

/// <summary>
/// Adds money to the character, 
/// </summary>
class Task_CollectMoney : public TaskNode<AIController>
{
public:
    /// <summary>
    /// Creates the task. 
    /// </summary>
    /// <param name="amount">How much money the character gets.</param>
    explicit Task_CollectMoney(int amount);

protected:
    /// <summary>
    /// Adds the money and succeeds 
    /// </summary>
    NodeResult StartTask(AIController& controller) override;

private:

    // How much money the character gets. Given when the tree is built.
    int amount;
};
