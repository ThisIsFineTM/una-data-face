#include <gtest/gtest.h>

#include "KernelTestDoubles.hpp"

#include "FaceOptions.hpp"

using SDK::TestSupport::KernelFixture;

TEST(FaceOptions, DefaultsWithoutAFile)
{
    KernelFixture fixture;

    const FaceOptions options = FaceOptions::load(fixture.kernel);

    EXPECT_EQ(options.clock, ClockOption::WATCH);
    EXPECT_FALSE(options.celsius);
    EXPECT_FALSE(options.inHg);
}

TEST(FaceOptions, ReadsTheUsersChoices)
{
    KernelFixture fixture;
    fixture.fileSystem.seedFile("app_config.json",
        R"({"schema":1,"values":{"clockStyle":2,"temperatureCelsius":true,"pressureInchesHg":true}})");

    const FaceOptions options = FaceOptions::load(fixture.kernel);

    EXPECT_EQ(options.clock, ClockOption::H24);
    EXPECT_TRUE(options.celsius);
    EXPECT_TRUE(options.inHg);
}

TEST(FaceOptions, KeepsAnOutOfRangeClockStyleInRange)
{
    KernelFixture fixture;
    fixture.fileSystem.seedFile("app_config.json",
        R"({"schema":1,"values":{"clockStyle":24}})");

    EXPECT_EQ(FaceOptions::load(fixture.kernel).clock, ClockOption::H24);
}

TEST(FaceOptions, IgnoresACorruptFile)
{
    KernelFixture fixture;
    fixture.fileSystem.seedFile("app_config.json", R"({"schema":1,"values":{)");

    const FaceOptions options = FaceOptions::load(fixture.kernel);

    EXPECT_EQ(options.clock, ClockOption::WATCH);
    EXPECT_FALSE(options.celsius);
}
