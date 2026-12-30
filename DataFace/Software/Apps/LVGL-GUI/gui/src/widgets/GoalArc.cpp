/**
 * @file    GoalArc.cpp
 * @brief   A rim gauge: a grey track and a coloured fill.
 */

#include "gui/widgets/GoalArc.hpp"

#include "SDK/GUI/Color.hpp"
#include "SDK/GUI/LVGL/Draw.hpp"

namespace Draw = SDK::LVGL::Draw;

namespace
{
constexpr int32_t kRadius = 109;
constexpr int32_t kWidth  = 15;
} // namespace

GoalArc::GoalArc(lv_obj_t* parent, int32_t startDeg, int32_t endDeg,
                 uint32_t color, bool fromEnd)
    : mStart(startDeg)
    , mEnd(endDeg)
    , mFromEnd(fromEnd)
{
    Draw::arc(parent, SDK::LVGL::kCx, SDK::LVGL::kCy, kRadius, kWidth,
              mStart, mEnd, SDK::GUI::Color::GRAY_DARK);
    mFill = Draw::arc(parent, SDK::LVGL::kCx, SDK::LVGL::kCy, kRadius, kWidth,
                      mStart, mEnd, color);
    Draw::setHidden(mFill, true);
}

void GoalArc::setProgress(uint32_t current, uint32_t total)
{
    int32_t filled = 0;
    if (total != 0u) {
        const uint32_t done = (current < total) ? current : total;
        filled = static_cast<int32_t>(
            (static_cast<uint64_t>(done) * static_cast<uint32_t>(mEnd - mStart)) / total);
    }

    // A zero span would still draw its rounded caps, so hide it instead.
    Draw::setHidden(mFill, filled <= 0);
    if (filled > 0) {
        if (mFromEnd) {
            Draw::setArc(mFill, mEnd - filled, mEnd);
        } else {
            Draw::setArc(mFill, mStart, mStart + filled);
        }
    }
}
