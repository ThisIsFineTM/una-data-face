/**
 * @file    MainScreen.cpp
 * @brief   The face: a clock over three rows of readings, inside a compass
 *          ring with a light orange segment that marks north.
 */

#include "gui/screens/MainScreen.hpp"

#include <cmath>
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
constexpr int32_t kDateY     = 34;
constexpr int32_t kClockY    = 56;
constexpr int32_t kHrY       = 112;
constexpr int32_t kAirY      = 172;  ///< Temperature and pressure
// constexpr int32_t kPlaceY    = 205;  ///< Heading and altitude
constexpr int32_t kStepsY    = 142;  ///< Steps and activity minutes

// Two-column rows, set left of centre: the right-hand text is the longer one.
constexpr int32_t kColumnW   = 90;
constexpr int32_t kLeftX     = 18;
constexpr int32_t kRightX    = 120;

constexpr int32_t kHrIconW   = 23;
constexpr int32_t kHrIconGap = 6;

// The activity-time symbol.
constexpr int32_t kClockDotX = 151;
constexpr int32_t kClockDotY = 152;
constexpr int32_t kClockDotR = 8;
constexpr int32_t kShortHand = kClockDotR * 3 / 4;

// The compass ring. Angles are clockwise from 12 o'clock.
constexpr int32_t kRingRadius = 111;
constexpr int32_t kRingWidth  = 12;
constexpr int32_t kNorthHalf  = 4;   ///< Half the north segment, before its caps

// The "N" on the segment: a label box centred on the ring.
constexpr int32_t kNorthW     = 20;
constexpr int32_t kNorthCapY  = 10;  ///< Label top to the middle of a capital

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

    mBattery     = std::make_unique<BatteryGauge>(mRoot, 98, 203);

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

    Draw::box(mRoot, 30, 136, 180, 2, Color::GRAY_DARK);
    Draw::box(mRoot, 40, 166, 160, 2, Color::GRAY_DARK);
    // Draw::box(mRoot, 50, 202, 140, 2, Color::GRAY_DARK);

    const auto row = [this](int32_t x, int32_t y, int32_t w,
                            lv_text_align_t align, uint32_t color) {
        return Draw::label(mRoot, &poppins_medium_14, "", x, y, w, align, color);
    };

    mHrIcon   = Draw::image(mRoot, &icon_hr, 0, kHrY - 1);
    mHr       = row(0, kHrY, 180, LV_TEXT_ALIGN_LEFT, Color::WHITE);
    mTemp     = row(kLeftX, kAirY, kColumnW, LV_TEXT_ALIGN_RIGHT, Color::YELLOW_DARK);
    // mHeading  = row(kLeftX, kPlaceY, kColumnW, LV_TEXT_ALIGN_RIGHT, 0x00C0C0u);
    mPressure = row(kRightX, kAirY, kColumnW, LV_TEXT_ALIGN_LEFT, Color::WHITE);
    // mAltitude = row(kRightX, kPlaceY, kColumnW, LV_TEXT_ALIGN_LEFT, Color::WHITE);

    Draw::image(mRoot, &icon_steps, 62, kStepsY - 1);
    mSteps    = row(84, kStepsY, 50, LV_TEXT_ALIGN_LEFT, Color::WHITE);
    // Activity time: a little clock, hands cut in black.
    Draw::dot(mRoot, kClockDotX, kClockDotY, kClockDotR, 0x00C0C0u);
    Draw::box(mRoot, kClockDotX - 1, kClockDotY - kClockDotR, 2, kClockDotR,
              Color::BLACK);
    Draw::box(mRoot, kClockDotX, kClockDotY - 1, kShortHand, 2, Color::BLACK);
    mActivity = row(167, kStepsY, 40, LV_TEXT_ALIGN_LEFT, Color::WHITE);

    lv_obj_t* ring = Draw::arc(mRoot, SDK::LVGL::kCx, SDK::LVGL::kCy, kRingRadius,
                               kRingWidth, 0, 180, Color::GRAY_DARK);
    Draw::setArc(ring, 0, 360);  // A span of a full turn closes the ring.
    // Last, so it rides over the track.
    mNorth = Draw::arc(mRoot, SDK::LVGL::kCx, SDK::LVGL::kCy, kRingRadius,
                       kRingWidth, -kNorthHalf, kNorthHalf, Color::YELLOW_DARK);
    mNorthLetter = Draw::label(mRoot, &poppins_medium_14, "N", 0, 0, kNorthW,
                               LV_TEXT_ALIGN_CENTER, Color::BLACK);

    // Draw what the model already knows, so the first frame is complete.
    updateClock();
    updateDate();
    onBatteryLevel(mModel.batteryLevel());
    onHealth(mModel.health());
    onEnvironment(mModel.environment());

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
    lv_label_set_text_fmt(mActivity, "%sm", minutes);

    updateHeartRate(health);
}

void MainScreen::updateHeartRate(const DailyHealth& health)
{
    char now[8] = "---";
    char avg[8] = "---";
    if (health.bpm != 0u) {
        std::snprintf(now, sizeof(now), "%u", static_cast<unsigned>(health.bpm));
    }
    if (health.avgBpm != 0u) {
        std::snprintf(avg, sizeof(avg), "%u", static_cast<unsigned>(health.avgBpm));
    }
    char oxygen[16] = "";
    if (health.hasSpo2) {
        char spo2[8] = "--";
        if (health.spo2 != 0u) {
            std::snprintf(spo2, sizeof(spo2), "%u", static_cast<unsigned>(health.spo2));
        }
        std::snprintf(oxygen, sizeof(oxygen), "  O2 %s%%", spo2);
    }
    lv_label_set_text_fmt(mHr, "%s | %s bpm%s", now, avg, oxygen);

    const int32_t textW = textWidth(mHr, &poppins_medium_14);
    const int32_t x = (kFaceWidth - (kHrIconW + kHrIconGap + textW)) / 2;
    lv_obj_set_x(mHrIcon, x);
    place(mHr, x + kHrIconW + kHrIconGap, textW);
}

void MainScreen::onEnvironment(const CustomMessage::EnvironmentData& env)
{
    using Env = CustomMessage::EnvironmentData;

    const char tempUnit = (env.units & Env::CELSIUS) ? 'C' : 'F';
    if (env.valid & Env::HAS_TEMPERATURE) {
        lv_label_set_text_fmt(mTemp, "%d\u00B0%c",
                              static_cast<int>(env.temperature), tempUnit);
    } else {
        lv_label_set_text_fmt(mTemp, "--\u00B0%c", tempUnit);
    }

    const bool     inHg     = (env.units & Env::INCHES_HG) != 0;
    const unsigned pressure = env.pressure;
    if (!(env.valid & Env::HAS_PRESSURE)) {
        lv_label_set_text(mPressure, inHg ? "--.-- inHg" : "---- hPa");
    } else if (inHg) {
        lv_label_set_text_fmt(mPressure, "%u.%02u inHg",
                              pressure / 100u, pressure % 100u);
    } else {
        lv_label_set_text_fmt(mPressure, "%u hPa", pressure);
    }

//    if (env.valid & Env::HAS_ALTITUDE) {
//        lv_label_set_text_fmt(mAltitude, "%d ft", static_cast<int>(env.altitudeFt));
//    } else {
//        lv_label_set_text(mAltitude, "---- ft");
//    }

    const bool heading = env.compass == Env::Compass::VALID;
    Draw::setHidden(mNorth, !heading);
    Draw::setHidden(mNorthLetter, !heading);
    if (!heading) {
//        lv_label_set_text(mHeading, env.compass == Env::Compass::UNCALIBRATED
//                                        ? "CAL" : "--");
        return;
    }

//    static const char* const kPoints[] = { "N", "NE", "E", "SE",
//                                           "S", "SW", "W", "NW" };
    const int deg = env.headingDeg;
//    lv_label_set_text_fmt(mHeading, "%s %d\u00B0",
//                          kPoints[((deg * 2 + 45) / 90) % 8], deg);

    // North lies the heading's angle anticlockwise from 12 o'clock.
    const int32_t north = (360 - deg) % 360;
    Draw::setArc(mNorth, north - kNorthHalf, north + kNorthHalf);

    // The letter stays upright and rides in the middle of the segment.
    const float rad = static_cast<float>(north) * 3.14159265f / 180.0f;
    const int32_t x = SDK::LVGL::kCx +
        static_cast<int32_t>(std::lround(kRingRadius * std::sin(rad)));
    const int32_t y = SDK::LVGL::kCy -
        static_cast<int32_t>(std::lround(kRingRadius * std::cos(rad)));
    lv_obj_set_pos(mNorthLetter, x - kNorthW / 2, y - kNorthCapY);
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
