/**
 * @file    MainScreen.hpp
 * @brief   The face: two goal gauges round a clock and three rows.
 *
 * A clockface gets no button events and has this one screen.
 */

#ifndef MAIN_SCREEN_HPP
#define MAIN_SCREEN_HPP

#include <memory>

#include "lvgl.h"

#include "gui/model/Model.hpp"
#include "gui/model/ModelListener.hpp"
#include "gui/widgets/BatteryGauge.hpp"
#include "gui/widgets/GoalArc.hpp"

class MainScreen : public ModelListener
{
public:
    explicit MainScreen(Model& model);
    ~MainScreen() override;

    MainScreen(const MainScreen&)            = delete;
    MainScreen& operator=(const MainScreen&) = delete;

    lv_obj_t* root() const { return mRoot; }

private:
    void onTime(const WallTime& time) override;
    void onClockStyle(const ClockStyle& style) override;
    void onBatteryLevel(uint8_t level) override;
    void onHealth(const DailyHealth& health) override;
    void onGoals(const DailyGoals& goals) override;

    /// Write and centre the clock: hour, separator and minute as one group.
    void updateClock();
    /// Write and centre the date: the day name and the rest, in two colours.
    void updateDate();
    void updateGauges();

    Model&    mModel;
    lv_obj_t* mRoot = nullptr;

    lv_obj_t* mHour     = nullptr;
    lv_obj_t* mColon    = nullptr;
    lv_obj_t* mMinute   = nullptr;
    lv_obj_t* mDay      = nullptr;
    lv_obj_t* mDateRest = nullptr;
    lv_obj_t* mSteps    = nullptr;
    lv_obj_t* mActivity = nullptr;
    lv_obj_t* mHr       = nullptr;

    std::unique_ptr<GoalArc>      mStepsArc;
    std::unique_ptr<GoalArc>      mActivityArc;
    std::unique_ptr<BatteryGauge> mBattery;
};

#endif // MAIN_SCREEN_HPP
