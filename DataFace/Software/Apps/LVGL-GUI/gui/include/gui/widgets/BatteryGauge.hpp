/**
 * @file    BatteryGauge.hpp
 * @brief   A four-segment battery, 45 x 14 px.
 */

#ifndef BATTERY_GAUGE_HPP
#define BATTERY_GAUGE_HPP

#include <cstdint>

#include "lvgl.h"

class BatteryGauge
{
public:
    BatteryGauge(lv_obj_t* parent, int32_t x, int32_t y);

    /// Charge in percent. The first segment turns red below 25 %.
    void setLevel(uint8_t level);

private:
    static constexpr int kSegments = 4;

    /// Each segment is up to three rectangles, which round off its ends.
    lv_obj_t* mParts[kSegments][3] {};
};

#endif // BATTERY_GAUGE_HPP
