/**
 * @file    GoalArc.hpp
 * @brief   A rim gauge: a grey track and a coloured fill.
 */

#ifndef GOAL_ARC_HPP
#define GOAL_ARC_HPP

#include <cstdint>

#include "lvgl.h"

class GoalArc
{
public:
    /**
     * @param startDeg,endDeg The track, clockwise from 12 o'clock.
     * @param fromEnd         Fill anticlockwise from @p endDeg, for the
     *                        right-hand gauge, so both fill from the bottom.
     */
    GoalArc(lv_obj_t* parent, int32_t startDeg, int32_t endDeg,
            uint32_t color, bool fromEnd);

    /// Show @p current as a fraction of @p total. A zero total draws empty.
    void setProgress(uint32_t current, uint32_t total);

private:
    int32_t   mStart;
    int32_t   mEnd;
    bool      mFromEnd;
    lv_obj_t* mFill;
};

#endif // GOAL_ARC_HPP
