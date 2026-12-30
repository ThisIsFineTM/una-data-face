/**
 * @file    MainScreen.cpp
 * @brief   The face: two goal gauges round a clock and three rows.
 */

#include "gui/screens/MainScreen.hpp"

#include <cstdio>

#include "SDK/GUI/Color.hpp"
#include "SDK/GUI/LVGL/Draw.hpp"

#include "gui/Assets.hpp"
#include "gui/Format.hpp"

namespace Draw  = SDK::LVGL::Draw;
namespace Color = SDK::GUI::Color;

namespace
{
constexpr int32_t kFaceWidth = 240;

// Label tops, in px.
constexpr int32_t kDateY     = 51;
constexpr int32_t kClockY    = 73;
constexpr int32_t kStepsY    = 134;
constexpr int32_t kActivityY = 169;
constexpr int32_t kHrY       = 204;

// The room between hour and minute. The colon sits in it in the 12-hour form;
// the 24-hour form leaves it empty.
constexpr int32_t kSeparator12 = 24;
constexpr int32_t kSeparator24 = 5;

int32_t textWidth(lv_obj_t* label, const lv_font_t* font)
{
    lv_point_t size;
    lv_text_get_size(&size, lv_label_get_text(label), font, 0, 0,
                     LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    return size.x;
}

void place(lv_obj_t* label, int32_t x, int32_t width)
{
    lv_obj_set_x(label, x);
    lv_obj_set_width(label, width);
}
} // namespace

MainScreen::MainScreen(Model& model)
    : mModel(model)
{
    mRoot = lv_obj_create(nullptr);
    Draw::applyScreen(mRoot);

    mStepsArc    = std::make_unique<GoalArc>(mRoot, 229, 335, 0x00C0C0u, false);
    mActivityArc = std::make_unique<GoalArc>(mRoot, 25, 131, Color::YELLOW_DARK, true);
    mBattery     = std::make_unique<BatteryGauge>(mRoot, 98, 8);

    mDay      = Draw::label(mRoot, &poppins_semibold_15, "", 0, kDateY, 60,
                            LV_TEXT_ALIGN_LEFT, Color::YELLOW_DARK);
    mDateRest = Draw::label(mRoot, &poppins_semibold_15, "", 0, kDateY, 120,
                            LV_TEXT_ALIGN_LEFT, Color::WHITE);

    mHour   = Draw::label(mRoot, &poppins_semibold_60, "", 0, kClockY, 90,
                          LV_TEXT_ALIGN_LEFT, Color::WHITE);
    mColon  = Draw::label(mRoot, &poppins_semibold_60, ":", 0, kClockY, kSeparator12,
                          LV_TEXT_ALIGN_CENTER, Color::WHITE);
    mMinute = Draw::label(mRoot, &poppins_semibold_60, "", 0, kClockY, 90,
                          LV_TEXT_ALIGN_LEFT, Color::WHITE);

    Draw::box(mRoot, 53, 161, 134, 2, Color::GRAY_DARK);
    Draw::box(mRoot, 67, 196, 107, 2, Color::GRAY_DARK);

    Draw::image(mRoot, &icon_steps, 77, 133);
    Draw::image(mRoot, &icon_activity, 72, 171);
    Draw::image(mRoot, &icon_hr, 75, 204);

    mSteps    = Draw::label(mRoot, &poppins_medium_14, "", 109, kStepsY, 100,
                            LV_TEXT_ALIGN_LEFT, Color::WHITE);
    mActivity = Draw::label(mRoot, &poppins_medium_14, "", 109, kActivityY, 100,
                            LV_TEXT_ALIGN_LEFT, Color::WHITE);
    mHr       = Draw::label(mRoot, &poppins_medium_14, "", 109, kHrY, 100,
                            LV_TEXT_ALIGN_LEFT, Color::WHITE);

    // Draw what the model already knows, so the first frame is complete.
    updateClock();
    updateDate();
    onBatteryLevel(mModel.batteryLevel());
    onHealth(mModel.health());

    mModel.bind(this);
}

MainScreen::~MainScreen()
{
    mModel.bind(nullptr);
    lv_obj_delete(mRoot);
}

void MainScreen::onTime(const WallTime&)
{
    updateClock();
    updateDate();
}

void MainScreen::onClockStyle(const ClockStyle&)
{
    updateClock();
    updateDate();
}

void MainScreen::onBatteryLevel(uint8_t level)
{
    mBattery->setLevel(level);
}

void MainScreen::onHealth(const DailyHealth& health)
{
    char steps[16];
    Format::grouped(steps, sizeof(steps), health.steps);
    lv_label_set_text(mSteps, steps);

    char minutes[16];
    Format::grouped(minutes, sizeof(minutes), health.activityMinutes);
    lv_label_set_text_fmt(mActivity, "%s min", minutes);

    if (health.bpm == 0u) {
        lv_label_set_text(mHr, "--- bpm");
    } else {
        lv_label_set_text_fmt(mHr, "%u bpm", static_cast<unsigned>(health.bpm));
    }

    updateGauges();
}

void MainScreen::onGoals(const DailyGoals&)
{
    updateGauges();
}

void MainScreen::updateGauges()
{
    const DailyHealth health = mModel.health();
    const DailyGoals  goals  = mModel.goals();
    mStepsArc->setProgress(health.steps, goals.steps);
    mActivityArc->setProgress(health.activityMinutes, goals.activityMinutes);
}

void MainScreen::updateClock()
{
    const WallTime   time  = mModel.currentTime();
    const ClockStyle style = mModel.clockStyle();

    if (style.is12h) {
        const unsigned hour = (time.hour % 12u) == 0u ? 12u : (time.hour % 12u);
        lv_label_set_text_fmt(mHour, "%u", hour);
    } else {
        lv_label_set_text_fmt(mHour, "%02u", static_cast<unsigned>(time.hour));
    }
    lv_label_set_text_fmt(mMinute, "%02u", static_cast<unsigned>(time.minute));

    const int32_t hourW = textWidth(mHour, &poppins_semibold_60);
    const int32_t minW  = textWidth(mMinute, &poppins_semibold_60);
    const int32_t sepW  = style.is12h ? kSeparator12 : kSeparator24;

    int32_t x = (kFaceWidth - (hourW + sepW + minW)) / 2;
    place(mHour, x, hourW);
    place(mColon, x + hourW, sepW);
    place(mMinute, x + hourW + sepW, minW);
    Draw::setHidden(mColon, !style.is12h);
}

void MainScreen::updateDate()
{
    const WallTime   time  = mModel.currentTime();
    const ClockStyle style = mModel.clockStyle();

    const char* month = Format::kMonths[time.mon % 12u];
    char dayMonth[12];
    if (style.monthFirst) {
        std::snprintf(dayMonth, sizeof(dayMonth), "%s %u", month,
                      static_cast<unsigned>(time.mday));
    } else {
        std::snprintf(dayMonth, sizeof(dayMonth), "%u %s",
                      static_cast<unsigned>(time.mday), month);
    }

    lv_label_set_text(mDay, Format::kDays[time.wday % 7u]);
    if (style.is12h) {
        lv_label_set_text_fmt(mDateRest, " %s | %s", dayMonth,
                              time.hour >= 12u ? "PM" : "AM");
    } else {
        lv_label_set_text_fmt(mDateRest, " %s", dayMonth);
    }

    const int32_t dayW  = textWidth(mDay, &poppins_semibold_15);
    const int32_t restW = textWidth(mDateRest, &poppins_semibold_15);

    const int32_t x = (kFaceWidth - (dayW + restW)) / 2;
    place(mDay, x, dayW);
    place(mDateRest, x + dayW, restW);
}
