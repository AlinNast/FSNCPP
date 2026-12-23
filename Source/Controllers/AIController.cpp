#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "World/Building.h"
#include "World/World.h"                              // to find the home and the workplace
#include "Controllers/States/WorkingState.h"
#include "Controllers/States/AtHomeState.h"
#include "Controllers/States/IdleState.h"
#include "Controllers/States/WalkState.h"
#include "Controllers/States/RunState.h"
#include "Controllers/States/DailyScheduleGlobalState.h"
#include "Controllers/States/SleepingState.h"

AIController::AIController(Character& controlledCharacter)
    : character(controlledCharacter), stateMachine(*this)   // the state machine needs to know it belongs to this controller
{
    // Every controller builds its own decision tree
    BuildDecisionTree();
    

    // Starts Idle
    stateMachine.ChangeState(IdleState::Instance());
}


void AIController::BuildDecisionTree()
{
	// ---- The question (lamba function) ----
    
    // is true when the time is working hours
    auto isWorkTime = [](AIController& controller)
        {
            const int hour = controller.GetCharacter().GetWorld().GetClock().GetHour();
            return controller.GetCharacter().GetSchedule().workStartHour <= hour && hour < controller.GetCharacter().GetSchedule().workEndHour;
        };

    // ---- The orders  ----
    auto goToWork = [](AIController& controller)
        {
            controller.GoToWork();    
        };
    auto goToSleep = [](AIController& controller)
        {
            controller.GoToSleep(false);   
        };


	// ---- The tree (decisionTree becomes the owner of the Decision, Decision becomes the owner of its two Answers) ----
    decisionTree = std::make_unique<Decision<AIController>>(
        isWorkTime,
        std::make_unique<Answer<AIController>>("Work", goToWork),    // yes branch
        std::make_unique<Answer<AIController>>("Rest", goToSleep));   // no branch

}


void AIController::Update(float deltaTime)
{

    // What to do 
    if (!isBusy)
    {
        Decide();
    }
    // How to do it
    stateMachine.Update(deltaTime);
}

void AIController::Decide()
{
    // Ask the tree: it walks from the root down to the Answer that fits right now.
    const Answer<AIController>* newAnswer = decisionTree->MakeDecision(*this);

    // Failsafe: no answer (the path ended on an empty branch).
    if (newAnswer == nullptr)
    {
        return;
    }

    // Same answer as last time: the character is already doing it, so nothing changes.
    // Comparing the addresses works because the tree is built once: "Work" is always the same Answer object.
    if (newAnswer == currentAnswer)
    {
        return;
    }

    // A new answer: remember it, print it in the console, and give its order.
    currentAnswer = newAnswer;
    TraceLog(LOG_INFO, "AI: %s decided: %s", character.GetName().c_str(), currentAnswer->GetName().c_str());
    currentAnswer->GiveOrder(*this);
}



Character& AIController::GetCharacter()
{
    return character;
}

Vector2 AIController::GetTargetPosition() const
{
    return targetPosition;
}

void AIController::SetTargetPosition(Vector2 newTargetPosition)
{
    targetPosition = newTargetPosition;
}

void AIController::GoToWork()
{
    // No walking state first anymore: going to the workplace is the first part of the Working state's behavior tree.
    stateMachine.ChangeState(WorkingState::Instance());
}

void AIController::GoHome(bool shouldRun)
{
    const Building* home = character.GetWorld().FindHomeOf(character);
    if (home == nullptr)
    {
        TraceLog(LOG_WARNING, "AI: %s has no home to go to", character.GetName().c_str());
        return;
    }

    if (shouldRun)
    {
        RunToBuilding(*home, AtHomeState::Instance());
    }
    else
    {
        WalkToBuilding(*home, AtHomeState::Instance());
    }
}

void AIController::GoToSleep(bool shouldRun)
{
    // Same as GoHome, but the state on arrival is Sleeping instead of AtHome.
    const Building* home = character.GetWorld().FindHomeOf(character);
	// a character alwasy has a home, this is for debuging purposes
    if (home == nullptr)
    {
        TraceLog(LOG_WARNING, "AI: %s has no home to sleep in", character.GetName().c_str());
        return;
    }

    if (shouldRun)
    {
        RunToBuilding(*home, SleepingState::Instance());
    }
    else
    {
        WalkToBuilding(*home, SleepingState::Instance());
    }
}

void AIController::WalkToBuilding(const Building& building, State<AIController>* newStateOnArrival)
{
    // Everything Walk needs is set first, then the state changes, because Walk reads the target when it starts.
    // ChangeState always runs Exit and Enter, so this also works when the character is already walking.
    destinationBuilding = &building;
    stateOnArrival = newStateOnArrival;
    SetTargetPosition(building.GetEntrancePosition());
    stateMachine.ChangeState(WalkState::Instance());
}

void AIController::RunToBuilding(const Building& building, State<AIController>* newStateOnArrival)
{
    destinationBuilding = &building;
    stateOnArrival = newStateOnArrival;
    SetTargetPosition(building.GetEntrancePosition());
    stateMachine.ChangeState(RunState::Instance());
}

State<AIController>* AIController::GetStateOnArrival() const
{
    // No state chosen with the order: the character simply waits.
    if (stateOnArrival == nullptr)
    {
        return IdleState::Instance();
    }
    return stateOnArrival;
}

const Building* AIController::GetDestinationBuilding() const
{
    return destinationBuilding;
}

void AIController::WalkInsideDestinationBuilding()
{
    // No building failsafe
    if (destinationBuilding == nullptr)
    {
        return;
    }

    // might change this later with pathfinding
    character.WalkTo(destinationBuilding->GetRandomPositionInside());
}

StateMachine<AIController>& AIController::GetStateMachine()
{
    return stateMachine;
}

const char* AIController::GetCurrentStateName() const
{
    const State<AIController>* currentState = stateMachine.GetCurrentState();

    // nullptr only before the first ChangeState, which the constructor already did, but better safe than crashing.
    if (currentState == nullptr)
    {
        return "None";
    }
    return currentState->GetName();
}

void AIController::SetBusy(bool newIsBusy)
{
    isBusy = newIsBusy;
}

bool AIController::IsBusy() const
{
    return isBusy;
}

void AIController::SetCalled(bool newIsCalled)
{
    isCalled = newIsCalled;
}

bool AIController::IsCalled() const
{
    return isCalled;
}

void AIController::RunBehaviorTree(std::unique_ptr<BehaviorTreeNode<AIController>> newBehaviorTree)
{
    // The controller becomes the owner of the new tree. If a tree was still running,
    // the assignment deletes the old one (unique_ptr does that by itself).
    behaviorTree = std::move(newBehaviorTree);
    // While a tree runs, the character is busy: the decision tree waits until the tree is done.
    SetBusy(true);
    // A call from before this tree does not count anymore.
    SetCalled(false);
}

void AIController::UpdateBehaviorTree(float deltaTime)
{
    // No tree - nothing to do.
    if (behaviorTree == nullptr)
    {
        return;
    }

    const NodeResult result = behaviorTree->Update(*this, deltaTime);

    // Still busy (for example walking): tick it again at the next update.
    if (result == NodeResult::InProgress)
    {
        return;
    }

    // Finished: print it and stop the tree
    TraceLog(LOG_INFO, "AI: %s's behavior tree finished: %s", character.GetName().c_str(),
        result == NodeResult::Succeeded ? "Succeeded" : "Failed");
    StopBehaviorTree();
}

void AIController::StopBehaviorTree()
{
    // reset() deletes the tree (the root deletes its children, and so on) and leaves behaviorTree empty.
    behaviorTree.reset();
    // No tree anymore (it finished, or the state stopped it): the decision tree can choose again.
    SetBusy(false);
}
