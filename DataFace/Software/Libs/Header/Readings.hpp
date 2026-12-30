/**
 * @file    Readings.hpp
 * @brief   The face's rules for turning sensor readings into what it shows.
 *
 * Plain functions with no kernel, so that the host tests can reach them.
 */

#ifndef READINGS_HPP
#define READINGS_HPP

#include <cmath>
#include <cstdint>

/// The clock option, with the values the config file stores.
enum class ClockOption : int32_t { WATCH = 0, H12 = 1, H24 = 2 };

namespace Readings
{

/// Below this the reading is not a human heart rate, whatever the sensor says.
constexpr float kMinPlausibleBpm = 20.0f;

/// Trust runs 0-3, and 0 means no signal.
constexpr float kMinTrustLevel = 1.0f;
constexpr float kMaxTrustLevel = 3.0f;

constexpr float kMinPlausibleSpo2 = 70.0f;

/// Heading step on screen, so hand tremor does not redraw the face.
constexpr int32_t kHeadingStepDeg = 5;

constexpr float kFeetPerMetre     = 3.28084f;
constexpr float kPascalsPerInchHg = 3386.389f;

inline bool isHeartRateTrusted(float bpm, float trustLevel)
{
    return (bpm > kMinPlausibleBpm) &&
           (trustLevel >= kMinTrustLevel) && (trustLevel <= kMaxTrustLevel);
}

/// Trust is taken to work as it does for heart rate: 0 is no signal.
inline bool isSpo2Trusted(float saturation, float trustLevel)
{
    return (trustLevel >= kMinTrustLevel) &&
           (saturation >= kMinPlausibleSpo2) && (saturation <= 100.0f);
}

/// How much longer a reading taken at @p heldAt stays on screen, or 0 once it
/// has aged out. Unsigned, so it stays right across the tick's wrap.
inline uint32_t holdRemainingMs(uint32_t heldAt, uint32_t now, uint32_t holdMs)
{
    const uint32_t elapsed = now - heldAt;
    return (elapsed >= holdMs) ? 0u : holdMs - elapsed;
}

/// How much of the current minute is left. Never zero.
inline uint32_t msToNextMinute(uint32_t second)
{
    return (60u - (second % 60u)) * 1000u;
}

/// Whole degrees in the chosen unit.
inline int16_t temperature(float celsius, bool inCelsius)
{
    return static_cast<int16_t>(
        std::lround(inCelsius ? celsius : celsius * 9.0f / 5.0f + 32.0f));
}

/// Whole hPa, or hundredths of an inch of mercury.
inline uint16_t pressure(float pascals, bool inInchesHg)
{
    return static_cast<uint16_t>(std::lround(
        inInchesHg ? pascals * 100.0f / kPascalsPerInchHg : pascals / 100.0f));
}

inline int32_t feet(float metres)
{
    return static_cast<int32_t>(std::lround(metres * kFeetPerMetre));
}

/// A bearing in [0, 360] rounded to the on-screen step, in [0, 360).
inline int16_t steppedHeading(float degrees)
{
    const int32_t stepped = static_cast<int32_t>(
        std::lround(degrees / kHeadingStepDeg)) * kHeadingStepDeg;
    return static_cast<int16_t>(stepped % 360);
}

inline bool is12Hour(ClockOption option, bool watchIs12h)
{
    return (option == ClockOption::WATCH) ? watchIs12h
                                          : (option == ClockOption::H12);
}

} // namespace Readings

#endif // READINGS_HPP
