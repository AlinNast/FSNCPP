// GameClock.h : the time of the game world (day, hour, minute) and how fast it runs.

#pragma once

/// <summary>
/// The game time. At speed x1, one real second is one game minute, so a game day lasts 24 real minutes.
/// The speed can be doubled up to x16 and halved back down to x1.
/// The World owns the one clock of the game, and everybody else reads the time from it.
///
/// The clock does not multiply by the speed itself: at x4 the World calls Advance four times per frame,
/// together with the AI and the movement, so the whole world speeds up at the same time (see World::Update).
/// </summary>
class GameClock
{
public:
    /// <summary>
    /// Creates a clock on day 1 at the given time, running at speed x1.
    /// </summary>
    /// <param name="startHour">0 to 23.</param>
    /// <param name="startMinute">0 to 59.</param>
    GameClock(int startHour, int startMinute);

    /// <summary>
    /// Moves the time forward by one simulation step.
    /// </summary>
    /// <param name="realSeconds">Real seconds of this step (the frame time).</param>
    void Advance(float realSeconds);

    /// <summary>
    /// Doubles the speed of time: x1, x2, x4, x8, x16. Does nothing at x16.
    /// </summary>
    void SpeedUp();

    /// <summary>
    /// Halves the speed of time: x16, x8, x4, x2, x1. Does nothing at x1.
    /// </summary>
    void SlowDown();

    int GetDay() const;              // 1 on the first day
    int GetHour() const;             // 0 to 23
    int GetMinute() const;           // 0 to 59
    int GetSpeedMultiplier() const;  // 1, 2, 4, 8 or 16
    float GetTotalMinutes() const;

    /// <summary>
    /// True only during the one step in which the clock passed hour:00 (8 means 08:00).
    /// Lets the AI react once when an hour starts, instead of every frame while that hour lasts.
    /// </summary>
    /// <param name="hour">The hour of the day to check, 0 to 23.</param>
    bool HasJustReachedHour(int hour) const;

    bool HasJustStartedNewHour() const;

private:
    static constexpr double gameMinutesPerRealSecond = 1.0;   // at speed x1
    static constexpr double minutesPerHour = 60.0;
    static constexpr double minutesPerDay = 24.0 * 60.0;
    static constexpr int slowestSpeedMultiplier = 1;
    static constexpr int fastestSpeedMultiplier = 32;   // at x16 a game day lasts 1 minute 30 seconds

    // Game minutes since day 1 at 00:00. A double (not a float) so it stays precise after many days.
    float totalMinutes = 0.0;

    // totalMinutes as it was just before the last Advance, to know which hours started during it.
    float totalMinutesBeforeLastAdvance = 0.0;

    // How many simulation steps the World runs per frame: 1, 2, 4, 8 or 16.
    int speedMultiplier = 1;
};
