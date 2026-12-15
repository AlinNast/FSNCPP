// AIController.h : the "mind" of a character. A finite state machine inside it decides what to do,

#pragma once

#include "raylib.h"                     // Vector2
#include "StateMachine/StateMachine.h"  // the generic finite state machine
#include <memory>                       // std::unique_ptr, the controller owns its decision tree
#include "DecisionTree.h"               // the generic decision tree

class Character;   // forward declaration: AIController.cpp and the states include the full class
class Building;    // forward declaration: AIController.cpp includes the full class

/// <summary>
/// The decision tree changes the state of this controller.
/// </summary>
class AIController
{
public:
    /// <summary>
    /// Creates the mind of one character and starts
    /// </summary>
    /// <param name="controlledCharacter">The body this mind gives orders to.</param>
    explicit AIController(Character& controlledCharacter);

    /// <summary>
    /// Runs one simulation step decision tree decides WHAT to do,
    /// then the current state of the state machine does it.
    /// </summary>
    void Update(float deltaTime);

    /// <summary>
    /// The character this controller gives orders to. Used by the states.
    /// </summary>
    Character& GetCharacter();

    /// <summary>
    /// Where the character was told to go
    /// </summary>
    Vector2 GetTargetPosition() const;

    /// <summary>
    /// Changes where Walk and Run will send the character. Set it before changing to one of those states.
    /// </summary>
    void SetTargetPosition(Vector2 newTargetPosition);

    // ---------------- Orders: the daily routine ----------------
    // Used by the daily schedule and by the test keys W and H.

    /// <summary>
    /// Sends the character to its workplace. 
    /// </summary>
    /// <param name="shouldRun">True to run, false to walk.</param>
    void GoToWork(bool shouldRun);

    /// <summary>
    /// Sends the character to its home.
    /// </summary>
    /// <param name="shouldRun">True to run, false to walk.</param>
    void GoHome(bool shouldRun);

    /// <summary>
    /// Sends the character home to sleep: it walks to its house and is Sleeping once there.
    /// </summary>
    /// <param name="shouldRun">True to run, false to walk.</param>
    void GoToSleep(bool shouldRun);

    // ---------------- Orders: go to a building ----------------

    /// <summary>
    /// Sends the character walking to the entrance of a building (the point just outside its door).
    /// Later the pathfinding takes over inside these two functions, with the entrance as its goal,
    /// </summary>
    /// <param name="building">Where to go.</param>
    /// <param name="newStateOnArrival">The state to switch to once the character arrives. nullptr (the default) means Idle.</param>
    void WalkToBuilding(const Building& building, State<AIController>* newStateOnArrival = nullptr);

    /// <summary>
    /// Same as WalkToBuilding, but running.
    /// </summary>
    void RunToBuilding(const Building& building, State<AIController>* newStateOnArrival = nullptr);

    /// <summary>
    /// The state Walk and Run switch to when the character arrives. Idle if the order did not choose one.
    /// </summary>
    State<AIController>* GetStateOnArrival() const;

    /// <summary>
    /// The building of the last order, or nullptr if there was none yet.
    /// The Working, AtHome and Sleeping states use it to know which building they are in.
    /// </summary>
    const Building* GetDestinationBuilding() const;

    /// <summary>
    /// Makes the character walk from the door to a random spot inside the destination building.
    /// Called by the Working and AtHome states when they start. Currently no wall collision happens
    /// </summary>
    void WalkInsideDestinationBuilding();

    /// <summary>
    /// The state machine, so a state can switch to another state (for example Walk to Idle).
    /// </summary>
    StateMachine<AIController>& GetStateMachine();

    /// <summary>
    /// Name of the current state, shown under the character.
    /// </summary>
    const char* GetCurrentStateName() const;

private:
    // The body this mind controls. 
    Character& character;

    // Where Walk and Run send the character.
    Vector2 targetPosition = { 0.0f, 0.0f };

    // The state Walk and Run switch to on arrival. nullptr means Idle.
    State<AIController>* stateOnArrival = nullptr;

    // The building the last order sent the character to. nullptr before the first order.
    // Safe to keep: the World never adds or removes buildings after it starts.
    const Building* destinationBuilding = nullptr;

    // The finite state machine that runs for  this controller.
    StateMachine<AIController> stateMachine;

    /// <summary>
    /// Builds the decision tree of this controller. Called once, by the constructor.
    /// </summary>
    void BuildDecisionTree();

    // The decision tree of this character: decides WHAT to do.
    // Only the root is kept here
    std::unique_ptr<DecisionTreeNode<AIController>> decisionTree;

    /// <summary>
    /// Asks the decision tree what to do. If the answer is different from the current one,
    /// it becomes the current answer and gives its order 
    /// </summary>
    void Decide();

    const Answer<AIController>* currentAnswer = nullptr;

    // The hour of the clock when the tree was asked the last time.
    // -1 is never a real hour, so the very first Update always asks the tree.
    int hourOfLastDecision = -1;
};
