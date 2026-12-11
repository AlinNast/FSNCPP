#include "Controllers/States/DailyScheduleGlobalState.h"
#include "Controllers/States/IdleState.h"
#include "Controllers/States/WalkState.h"
#include "Controllers/States/RunState.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "World/World.h"   //  World keeps the clock

// ---- The schedule ----
static constexpr int runToTheLeftHour = 8;    // 08:00
static constexpr int walkToTheRightHour = 16; // 16:00
static constexpr int goIdleHour = 22;         // 22:00, idle until 08:00 the next day

// How far from the left or right edge of the window the character goes, in pixels.
static constexpr float distanceFromTheEdge = 100.0f;

DailyScheduleGlobalState* DailyScheduleGlobalState::Instance()
{
    static DailyScheduleGlobalState instance;   // created once, shared by every controller
    return &instance;
}

void DailyScheduleGlobalState::Enter(AIController& /*controller*/)
{
}

void DailyScheduleGlobalState::Execute(AIController& controller, float /*deltaTime*/)
{
    // The character knows its world, and the world keeps the time.
    Character& character = controller.GetCharacter();
    const GameClock& clock = character.GetWorld().GetClock();

    // "Left" and "right" keep the height the character is at, so it moves sideways.
    const float currentHeight = character.GetKinematic().position.y;

    if (clock.HasJustReachedHour(runToTheLeftHour))
    {
        controller.SetTargetPosition({ distanceFromTheEdge, currentHeight });
        controller.GetStateMachine().ChangeState(RunState::Instance());
    }
    else if (clock.HasJustReachedHour(walkToTheRightHour))
    {
        controller.SetTargetPosition({ GetScreenWidth() - distanceFromTheEdge, currentHeight });
        controller.GetStateMachine().ChangeState(WalkState::Instance());
    }
    else if (clock.HasJustReachedHour(goIdleHour))
    {
        controller.GetStateMachine().ChangeState(IdleState::Instance());
    }
}

void DailyScheduleGlobalState::Exit(AIController& /*controller*/)
{
}

const char* DailyScheduleGlobalState::GetName() const
{
    return "Daily schedule";
}
