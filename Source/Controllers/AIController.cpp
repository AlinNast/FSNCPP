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

AIController::AIController(Character& controlledCharacter)
    : character(controlledCharacter), stateMachine(*this)   // the state machine needs to know it belongs to this controller
{
    // Every controller builds its own decision tree
    BuildDecisionTree();
    // Test
    const Answer<AIController>* firstAnswer = decisionTree->MakeDecision(*this);
    if (firstAnswer != nullptr)
    {
        TraceLog(LOG_INFO, "AI: %s's decision tree answers: %s", character.GetName().c_str(), firstAnswer->GetName().c_str());
    }

    // The daily schedule watches the clock at every update, whatever the current state is.
    stateMachine.SetGlobalState(DailyScheduleGlobalState::Instance());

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
            return hour >= 8 && hour < 16;   // from 08:00 until 15:59
        };

	// ---- The tree (decisionTree becomes the owner of the Decision, Decision becomes the owner of its two Answers) ----
    decisionTree = std::make_unique<Decision<AIController>>(
        isWorkTime,
        std::make_unique<Answer<AIController>>("Work"),    // yes branch
        std::make_unique<Answer<AIController>>("Rest"));   // no branch
}


void AIController::Update(float deltaTime)
{
    // The global state (daily schedule) runs first, then the current state does its job,
    stateMachine.Update(deltaTime);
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

void AIController::GoToWork(bool shouldRun)
{
    // The World knows the buildings, the character knows its World.
    const Building* workplace = character.GetWorld().FindWorkplaceOf(character);
    if (workplace == nullptr)
    {
        TraceLog(LOG_WARNING, "AI: %s has no workplace to go to", character.GetName().c_str());
        return;
    }

    if (shouldRun)
    {
        RunToBuilding(*workplace, WorkingState::Instance());
    }
    else
    {
        WalkToBuilding(*workplace, WorkingState::Instance());
    }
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
