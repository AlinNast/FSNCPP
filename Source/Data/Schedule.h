// Schedule.h Every character gets its own when it is created.

#pragma once

/// <summary>
/// When a character works.-1 means no job and its used during building
/// </summary>
struct Schedule
{
    // Work schedule
    int workStartHour = -1;

    int workEndHour = -1;

};

