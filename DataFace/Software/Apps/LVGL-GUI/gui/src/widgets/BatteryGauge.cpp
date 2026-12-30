/**
 * @file    BatteryGauge.cpp
 * @brief   A four-segment battery, 45 x 14 px.
 */

#include "gui/widgets/BatteryGauge.hpp"

#include "SDK/GUI/Color.hpp"
#include "SDK/GUI/LVGL/Draw.hpp"

namespace Draw = SDK::LVGL::Draw;

namespace
{
struct Rect { int16_t x, y, w, h; };

constexpr Rect kShape[4][3] = {
    { {  0, 2,  2, 10 }, {  2, 0, 7, 14 }, {  9, 1, 1, 12 } },
    { { 11, 1,  1, 12 }, { 12, 0, 8, 14 }, { 20, 1, 1, 12 } },
    { { 22, 1,  1, 12 }, { 23, 0, 8, 14 }, { 31, 1, 1, 12 } },
    { { 33, 1,  1, 12 }, { 34, 0, 7, 14 }, { 41, 2, 3, 10 } },
};
} // namespace

BatteryGauge::BatteryGauge(lv_obj_t* parent, int32_t x, int32_t y)
{
    for (int s = 0; s < kSegments; ++s) {
        for (int p = 0; p < 3; ++p) {
            const Rect& r = kShape[s][p];
            mParts[s][p] = Draw::box(parent, x + r.x, y + r.y, r.w, r.h,
                                     SDK::GUI::Color::GRAY_DARK);
        }
    }
}

void BatteryGauge::setLevel(uint8_t level)
{
    for (int s = 0; s < kSegments; ++s) {
        // Segment s lights at 25 % steps; the first one for any charge at all.
        const bool lit = (s == 0) ? (level > 0) : (level >= 25 * s);
        uint32_t color = lit ? SDK::GUI::Color::TEAL : SDK::GUI::Color::GRAY_DARK;
        if (lit && (s == 0) && (level < 25)) {
            color = SDK::GUI::Color::RED;
        }
        for (lv_obj_t* part : mParts[s]) {
            lv_obj_set_style_bg_color(part, Draw::rgb(color), LV_PART_MAIN);
        }
    }
}
