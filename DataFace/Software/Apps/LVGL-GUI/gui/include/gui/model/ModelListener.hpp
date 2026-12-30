/**
 * @file    ModelListener.hpp
 * @brief   Changes the Model reports to the screen.
 */

#ifndef MODEL_LISTENER_HPP
#define MODEL_LISTENER_HPP

#include <cstdint>

#include "gui/model/Types.hpp"

class ModelListener
{
public:
    virtual ~ModelListener() = default;

    virtual void onTime(const WallTime& time) = 0;
    virtual void onClockStyle(const ClockStyle& style) = 0;
    virtual void onBatteryLevel(uint8_t level) = 0;
    virtual void onHealth(const DailyHealth& health) = 0;
    virtual void onGoals(const DailyGoals& goals) = 0;
};

#endif // MODEL_LISTENER_HPP
