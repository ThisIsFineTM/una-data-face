/**
 * @file    Types.hpp
 * @brief   The values the face draws.
 */

#ifndef MODEL_TYPES_HPP
#define MODEL_TYPES_HPP

#include <cstdint>

/// A clock reading, to the minute.
struct WallTime
{
    uint8_t hour;
    uint8_t minute;
    uint8_t mday;
    uint8_t wday;   ///< 0 = Sunday
    uint8_t mon;    ///< 0 = January

    bool operator==(const WallTime& o) const
    {
        return (hour == o.hour) && (minute == o.minute) &&
               (mday == o.mday) && (wday == o.wday) && (mon == o.mon);
    }
};

/// How the watch is set to write the time and the date.
struct ClockStyle
{
    bool is12h;       ///< 12-hour clock with a meridiem, rather than 24-hour
    bool monthFirst;  ///< "May 22" rather than "22 May"

    bool operator==(const ClockStyle& o) const
    {
        return (is12h == o.is12h) && (monthFirst == o.monthFirst);
    }
};

/// The day's readings. @c bpm is zero when there is no reading to trust.
struct DailyHealth
{
    uint32_t steps;
    uint32_t activityMinutes;
    uint16_t bpm;

    bool operator==(const DailyHealth& o) const
    {
        return (steps == o.steps) &&
               (activityMinutes == o.activityMinutes) && (bpm == o.bpm);
    }
};

/// The targets the two rim arcs are fractions of. Zero until known.
struct DailyGoals
{
    uint32_t steps;
    uint32_t activityMinutes;

    bool operator==(const DailyGoals& o) const
    {
        return (steps == o.steps) && (activityMinutes == o.activityMinutes);
    }
};

#endif // MODEL_TYPES_HPP
