/**
 * @file    MainScreen.hpp
 * @brief   The face: a clock over three rows of readings, inside a compass
 *          ring with a light orange segment that marks north.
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
    void onEnvironment(const CustomMessage::EnvironmentData& env) override;

    /// Write and centre the clock: hour, separator and minute as one group.
    void updateClock();
    /// Write and centre the date: the day name and the rest, in two colours.
    void updateDate();
    /// Centre the heart-rate icon and text as one group.
    void updateHeartRate(const DailyHealth& health);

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
    lv_obj_t* mHrIcon   = nullptr;
    lv_obj_t* mTemp     = nullptr;
    // lv_obj_t* mHeading  = nullptr;
    lv_obj_t* mPressure = nullptr;
    // lv_obj_t* mAltitude = nullptr;
    lv_obj_t* mNorth    = nullptr;  ///< Arc on the ring, towards north
    lv_obj_t* mNorthLetter = nullptr;  ///< "N" on that arc

    std::unique_ptr<BatteryGauge> mBattery;
};

#endif // MAIN_SCREEN_HPP
