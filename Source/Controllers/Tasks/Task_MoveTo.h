// Task_MoveTo.h : behavior tree task that walks the character to a location

#pragma once

#include "raylib.h"                     // Vector2
#include "Controllers/BehaviourTree.h"   // TaskNode and NodeResult

class AIController;   // forward declaration: Task_MoveTo.cpp includes the full class

/// <summary>
/// Walks the character to a location, and succeeds once it arrived.
/// The location is given when the tree is built
/// </summary>
class Task_MoveTo : public TaskNode<AIController>
{
public:
    /// <summary>
    /// Creates the task
    /// </summary>
    /// <param name="targetLocation">Where to walk to, in pixels.</param>
    explicit Task_MoveTo(Vector2 targetLocation);

protected:
    /// <summary>
    /// Gives the walk order
    /// </summary>
    NodeResult StartTask(AIController& controller) override;

    /// <summary>
    /// Succeeded once the character arrived
    /// </summary>
    NodeResult UpdateTask(AIController& controller, float deltaTime) override;

private:
    // Where to walk to. Chosen when the tree is built, never changes.
    Vector2 targetLocation;
};