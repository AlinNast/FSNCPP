// DecisionTree.h
#pragma once

#include <functional>   // std::function
#include <memory>       // std::unique_ptr, every node owns its children
#include <string>       // std::string, the name of an Answer
#include <utility>      // std::move

// Forward declaration: DecisionTreeNode returns an Answer, but Answer is written further down in this file.
template <typename OwnerType>
class Answer;

/// <summary>
/// The base of every node of the tree. There are two kinds of nodes:
///   Decision : a yes or no question with two branches
///   Answer   : a leaf, the end of a path, what the tree decided
/// </summary>
template <typename OwnerType>
class DecisionTreeNode
{
public:
    /// <summary>
    /// Deconstructor
    /// </summary>
    virtual ~DecisionTreeNode() = default;

    /// <summary>
    /// Walks down the tree from this node and returns the Answer at the end of the path.
    /// </summary>
    /// <param name="owner">Who asks the tree, for example the AIController. Every question receives it.</param>
    /// <returns>The Answer at the end of the path, or nullptr if the path ends on an empty branch.</returns>
    virtual const Answer<OwnerType>* MakeDecision(OwnerType& owner) const = 0;
};

/// <summary>
/// The dicsion in a decision tree
/// </summary>
template <typename OwnerType>
class Decision : public DecisionTreeNode<OwnerType>
{
public:
    /// <summary>
    /// Creates a decision. The decision becomes the owner of both branches.
    /// </summary>
    /// <param name="question">Returns true or false </param>
    /// <param name="yesBranch">The node to continue with when the answer is yes</param>
    /// <param name="noBranch">The node to continue with when the answer is no</param>
    Decision(std::function<bool(OwnerType&)> question,
        std::unique_ptr<DecisionTreeNode<OwnerType>> yesBranch,
        std::unique_ptr<DecisionTreeNode<OwnerType>> noBranch)
        : question(std::move(question))     // std::move hands the object over instead of copying it
        , yesBranch(std::move(yesBranch))   // a unique_ptr can never be copied, only moved
        , noBranch(std::move(noBranch))
    {
    }

    /// <summary>
    /// Asks the question, then lets the chosen branch continue the decision.
    /// </summary>
    const Answer<OwnerType>* MakeDecision(OwnerType& owner) const override
    {
        
        // .get() gives the plain pointer inside the unique_ptr, without taking the ownership away.
        const DecisionTreeNode<OwnerType>* chosenBranch = question(owner) ? yesBranch.get() : noBranch.get();

        // Failsafe: an empty branch means the tree has no answer for this path yet.
        if (chosenBranch == nullptr)
        {
            return nullptr;
        }

        // The chosen branch continues: another Decision asks its own question, an Answer returns itself.
        return chosenBranch->MakeDecision(owner);
    }

private:
    // The yes or no question. Receives the owner, returns true for yes.
    std::function<bool(OwnerType&)> question;

    // yes branch
    std::unique_ptr<DecisionTreeNode<OwnerType>> yesBranch;

    // no branch
    std::unique_ptr<DecisionTreeNode<OwnerType>> noBranch;
};

/// <summary>
/// A leaf of the tree: what the tree decided
/// </summary>
template <typename OwnerType>
class Answer : public DecisionTreeNode<OwnerType>
{
public:
    /// <summary>
    /// Creates an answer with a name.
    /// Basically a string
    /// </summary>
    /// <param name="name">What the tree decided</param>
    /// /// <param name="order">What the owner must do for this answer</param>
    explicit Answer(const std::string& name, std::function<void(OwnerType&)> order = nullptr)
        : name(name)
        , order(std::move(order))
    {
    }

    /// <summary>
    /// The end of the path: this leaf is the decision, so it returns itself.
    /// </summary>
    const Answer<OwnerType>* MakeDecision(OwnerType& /*owner*/) const override
    {
        return this;
    }

    /// <summary>
    /// Gives the order of this answer to the owner
    /// </summary>
    /// <param name="owner">the AIController.</param>
    void GiveOrder(OwnerType& owner) const
    {
        // A std::function counts as false when it holds no function.
        if (order)
        {
            order(owner);
        }
    }

    /// <summary>
    /// What the tree decided, for example "Work".
    /// </summary>
    const std::string& GetName() const
    {
        return name;
    }

private:
    // Never changes after the answer is created.
    std::string name;

    // What the owner must do for this answer. Empty for an answer that does nothing.
    std::function<void(OwnerType&)> order;
};

