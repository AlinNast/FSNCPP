// BehaviorTree.h : a generic behavior tree
#pragma once

#include <cstddef>   // std::size_t, the index of the running child
#include <memory>    // std::unique_ptr, every node owns its children
#include <utility>   // std::move
#include <vector>    // std::vector, the children of a composite node
#include <functional>   // std::function, the question of a LoopUntil

/// <summary>
/// What a node answers every time it is Updated
/// </summary>
enum class NodeResult
{
    Succeeded,   // finished, and it did what it had to do
    Failed,      // finished, but it could not do it
    InProgress   // not finished yet: update it again at the next update
};

/// <summary>
/// The base of every node, sequence or task
/// </summary>
template <typename OwnerType>
class BehaviorTreeNode
{
public:
    /// <summary>
    /// Virtual, so deleting a Sequence or a task through a BehaviorTreeNode pointer runs the right destructor.
    /// </summary>
    virtual ~BehaviorTreeNode() = default;

    /// <summary>
    /// Runs the node for one update and says how it is going.
    /// </summary>
    /// <param name="owner">Who runs the tree, the AIController. Every node receives it.</param>
    /// <param name="deltaTime">Seconds of this simulation step, for tasks that take time.</param>
    virtual NodeResult Update(OwnerType& owner, float deltaTime) = 0;
};

/// <summary>
/// A node with children , like a sequence that holds task childre
/// </summary>
template <typename OwnerType>
class CompositeNode : public BehaviorTreeNode<OwnerType>
{
public:
    /// <summary>
    /// Adds a child after the ones already added. The composite becomes its owner.
    /// </summary>
    void AddChild(std::unique_ptr<BehaviorTreeNode<OwnerType>> child)
    {
        children.push_back(std::move(child));
    }

protected:

    // The children, in the order they were added. The composite owns them.
    std::vector<std::unique_ptr<BehaviorTreeNode<OwnerType>>> children;

    // (0 is the first child).
    std::size_t currentChildIndex = 0;
};

/// <summary>
/// Runs its children one after the other
///   a child fails      : the sequence stops and fails
///   a child succeeds   : the next child starts, in the same update
///   every child succeeded : the sequence succeeds
/// </summary>
template <typename OwnerType>
class Sequence : public CompositeNode<OwnerType>
{
public:
    NodeResult Update(OwnerType& owner, float deltaTime) override
    {
        // In a template, the members of the base class must be written with "this->",
        // otherwise the compiler does not look for them in CompositeNode.
        while (this->currentChildIndex < this->children.size())
        {
            const NodeResult childResult = this->children[this->currentChildIndex]->Update(owner, deltaTime);

            // The child needs more time, the whole sequence waits for it.
            if (childResult == NodeResult::InProgress)
            {
                return NodeResult::InProgress;
            }

            // The child failed
            if (childResult == NodeResult::Failed)
            {
				this->currentChildIndex = 0; // starts again from the first child next time
                return NodeResult::Failed;
            }

            // The child succeeded: go on with the next child, in this same update.
            ++this->currentChildIndex;
        }

        // Every child succeeded. Next time it starts again from the first child.
        this->currentChildIndex = 0;
        return NodeResult::Succeeded;
    }
};


/// <summary>
/// Runs its one child again and again, until is finished is true
/// The question is asked at every update, so it also stops a child that is in the middle of something.
/// The tree would be deleted if it reaches end so this is a workaround restarting the tree
/// </summary>
template <typename OwnerType>
class LoopUntil : public BehaviorTreeNode<OwnerType>
{
public:
    /// <param name="isFinished">Receives the owner, returns true when the loop must stop.</param>
    /// <param name="child">The node to repeat. The loop becomes its owner.</param>
    LoopUntil(std::function<bool(OwnerType&)> isFinished, std::unique_ptr<BehaviorTreeNode<OwnerType>> child)
        : isFinished(std::move(isFinished))
        , child(std::move(child))
    {
    }

    NodeResult Update(OwnerType& owner, float deltaTime) override
    {
        if (isFinished(owner))
        {
            return NodeResult::Succeeded;
        }

        // The result of the child does not matter: when it is done, the next update starts it again.
        child->Update(owner, deltaTime);
        return NodeResult::InProgress;
    }

private:
    // The question that ends the loop.
    std::function<bool(OwnerType&)> isFinished;

    // The node that is repeated.
    std::unique_ptr<BehaviorTreeNode<OwnerType>> child;
};

/// <summary>
/// A leaf of the tree that does something
/// </summary>
template <typename OwnerType>
class TaskNode : public BehaviorTreeNode<OwnerType>
{
public:
    /// <summary>
    
    /// </summary>
    NodeResult Update(OwnerType& owner, float deltaTime) final
    {
        // ---- First update of the task ----
        if (!isExecuting)
        {
            const NodeResult startResult = StartTask(owner);

            // Done straight away (Succeeded or Failed): the task is over.
            if (startResult != NodeResult::InProgress)
            {
                return startResult;
            }

            // Needs more time: from the next update on, TickTask is called instead.
            isExecuting = true;
            return NodeResult::InProgress;
        }

        // ---- Next updates ----
        const NodeResult tickResult = UpdateTask(owner, deltaTime);

        // Finished
        if (tickResult != NodeResult::InProgress)
        {
            isExecuting = false;
        }
        return tickResult;
    }

protected:
    /// <summary>
    /// Called once, when the task starts
    /// </summary>
    virtual NodeResult StartTask(OwnerType& owner) = 0;

    /// <summary>
    /// Called at every update while the task is InProgress
    /// </summary>
    virtual NodeResult UpdateTask(OwnerType& /*owner*/, float /*deltaTime*/)
    {
        return NodeResult::Succeeded;
    }

private:
    // True from the moment StartTask answered InProgress until TickTask answers Succeeded or Failed.
    bool isExecuting = false;
};

