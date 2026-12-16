#include "Core/GameClock.h"

GameClock::GameClock(int startHour, int startMinute)
{
    totalMinutes = startHour * minutesPerHour + startMinute;

    // Nothing has happened yet, so no hour has "just started".
    totalMinutesBeforeLastAdvance = totalMinutes;
}

void GameClock::Advance(float realSeconds)
{
    totalMinutesBeforeLastAdvance = totalMinutes;
    totalMinutes += realSeconds * gameMinutesPerRealSecond;
}

void GameClock::SpeedUp()
{
    if (speedMultiplier < fastestSpeedMultiplier)
    {
        speedMultiplier *= 2;
    }
}

void GameClock::SlowDown()
{
    if (speedMultiplier > slowestSpeedMultiplier)
    {
        speedMultiplier /= 2;
    }
}

int GameClock::GetDay() const
{
    // static_cast<int> drops the decimals, so 1.7 days since the start is still day 1 (plus one, because we count from 1).
    return static_cast<int>(totalMinutes / minutesPerDay) + 1;
}

int GameClock::GetHour() const
{
    // Whole hours since the start, then % 24 keeps only the hour of today.
    return static_cast<int>(totalMinutes / minutesPerHour) % 24;
}

int GameClock::GetMinute() const
{
    // Whole minutes since the start, then % 60 keeps only the minute of this hour.
    return static_cast<int>(totalMinutes) % 60;
}

int GameClock::GetSpeedMultiplier() const
{
    return speedMultiplier;
}

float GameClock::GetTotalMinutes() const
{
    return totalMinutes;
}

bool GameClock::HasJustReachedHour(int hour) const
{
    // Whole hours since day 1 at 00:00, before and after the last Advance.
    const long long hoursBefore = static_cast<long long>(totalMinutesBeforeLastAdvance / minutesPerHour);
    const long long hoursNow = static_cast<long long>(totalMinutes / minutesPerHour);

    // Look at every hour that started during the last Advance. Usually there is none, sometimes one.
    // A loop instead of a single check, so even a very long step that jumps over several hours misses none.
    for (long long hourNumber = hoursBefore + 1; hourNumber <= hoursNow; ++hourNumber)
    {
        // % 24 turns "hours since day 1" into the hour of the day.
        if (hourNumber % 24 == hour)
        {
            return true;
        }
    }
    return false;
}

bool GameClock::HasJustStartedNewHour() const
{
    // Whole hours 
    const long long hoursBefore = static_cast<long long>(totalMinutesBeforeLastAdvance / minutesPerHour);
    const long long hoursNow = static_cast<long long>(totalMinutes / minutesPerHour);

    // Different numbers: an hour started during the last Advance.
    return hoursNow != hoursBefore;
}

