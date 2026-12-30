#include <gtest/gtest.h>

#include "Readings.hpp"

TEST(HeartRate, TrustedReadingsNeedSignalAndAPlausibleRate)
{
    EXPECT_TRUE(Readings::isHeartRateTrusted(72.0f, 1.0f));
    EXPECT_TRUE(Readings::isHeartRateTrusted(72.0f, 3.0f));
    EXPECT_FALSE(Readings::isHeartRateTrusted(72.0f, 0.0f));
    EXPECT_FALSE(Readings::isHeartRateTrusted(72.0f, 4.0f));
    EXPECT_FALSE(Readings::isHeartRateTrusted(20.0f, 3.0f));
}

TEST(Spo2, RejectsNoSignalAndImpossibleValues)
{
    EXPECT_TRUE(Readings::isSpo2Trusted(98.0f, 1.0f));
    EXPECT_TRUE(Readings::isSpo2Trusted(100.0f, 3.0f));
    EXPECT_FALSE(Readings::isSpo2Trusted(98.0f, 0.0f));
    EXPECT_FALSE(Readings::isSpo2Trusted(69.0f, 3.0f));
    EXPECT_FALSE(Readings::isSpo2Trusted(101.0f, 3.0f));
}

TEST(Hold, CountsDownAndThenExpires)
{
    EXPECT_EQ(Readings::holdRemainingMs(1000, 1000, 10000), 10000u);
    EXPECT_EQ(Readings::holdRemainingMs(1000, 10999, 10000), 1u);
    EXPECT_EQ(Readings::holdRemainingMs(1000, 11000, 10000), 0u);
    EXPECT_EQ(Readings::holdRemainingMs(1000, 50000, 10000), 0u);
}

TEST(Hold, SurvivesTheTickWrapping)
{
    EXPECT_EQ(Readings::holdRemainingMs(0xFFFFFF00u, 0x00000100u, 10000), 9488u);
}

TEST(Clock, WaitsForTheNextMinute)
{
    EXPECT_EQ(Readings::msToNextMinute(0), 60000u);
    EXPECT_EQ(Readings::msToNextMinute(59), 1000u);
    EXPECT_EQ(Readings::msToNextMinute(60), 60000u);  // leap second
}

TEST(Clock, OptionOverridesTheWatchOnlyWhenChosen)
{
    EXPECT_TRUE(Readings::is12Hour(ClockOption::WATCH, true));
    EXPECT_FALSE(Readings::is12Hour(ClockOption::WATCH, false));
    EXPECT_TRUE(Readings::is12Hour(ClockOption::H12, false));
    EXPECT_FALSE(Readings::is12Hour(ClockOption::H24, true));
}

TEST(Units, Temperature)
{
    EXPECT_EQ(Readings::temperature(0.0f, false), 32);
    EXPECT_EQ(Readings::temperature(22.0f, false), 72);
    EXPECT_EQ(Readings::temperature(-40.0f, false), -40);
    EXPECT_EQ(Readings::temperature(21.6f, true), 22);
}

TEST(Units, Pressure)
{
    EXPECT_EQ(Readings::pressure(101325.0f, false), 1013);
    EXPECT_EQ(Readings::pressure(101325.0f, true), 2992);  // 29.92 inHg
}

TEST(Units, Altitude)
{
    EXPECT_EQ(Readings::feet(0.0f), 0);
    EXPECT_EQ(Readings::feet(1000.0f), 3281);
    EXPECT_EQ(Readings::feet(-10.0f), -33);
}

TEST(Heading, RoundsToFiveDegreesAndWrapsAtNorth)
{
    EXPECT_EQ(Readings::steppedHeading(0.0f), 0);
    EXPECT_EQ(Readings::steppedHeading(47.4f), 45);
    EXPECT_EQ(Readings::steppedHeading(47.6f), 50);
    EXPECT_EQ(Readings::steppedHeading(358.0f), 0);
}
