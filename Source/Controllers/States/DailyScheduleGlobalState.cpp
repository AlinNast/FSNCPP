#include "Controllers/States/DailyScheduleGlobalState.h"
#include "Controllers/States/AtHomeState.h"
#include "Controllers/States/SleepingState.h"
#include "Controllers/AIController.h"
#include "Character/Character.h"
#include "World/World.h"   //  World keeps the clock

// ---- The schedule ---- later this becomes individual schedules for each character
static constexpr int goToWorkHour = 8;    // 08:00, everyone walks to work
static constexpr int goHomeHour = 16;     // 16:00, everyone walks home
static constexpr int goToSleepHour = 22;  // 22:00, everyone at home goes to sleep, until 08:00 the next day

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
    const GameClock& clock = controller.GetCharacter().GetWorld().GetClock();

    if (clock.HasJustReachedHour(goToWorkHour))
    {
        // Whatever the character is doing (usually Sleeping), it walks to work and starts Working there.
        controller.GoToWork(false);
    }
    else if (clock.HasJustReachedHour(goHomeHour))
    {
        // It walks home and is AtHome once there.
        controller.GoHome(false);
    }
    else if (clock.HasJustReachedHour(goToSleepHour))
    {
        // goes to sleep only if it is at home
        if (controller.GetStateMachine().GetCurrentState() == AtHomeState::Instance())
        {
            controller.GetStateMachine().ChangeState(SleepingState::Instance());
        }
    }
}

void DailyScheduleGlobalState::Exit(AIController& /*controller*/)
{
}

const char* DailyScheduleGlobalState::GetName() const
{
    return "Daily schedule";
}
