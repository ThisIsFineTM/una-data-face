#include <gtest/gtest.h>

#include <string>

#include "gui/Format.hpp"

static std::string grouped(uint32_t value)
{
    char buf[16];
    Format::grouped(buf, sizeof(buf), value);
    return buf;
}

TEST(Format, GroupsThousands)
{
    EXPECT_EQ(grouped(0), "0");
    EXPECT_EQ(grouped(999), "999");
    EXPECT_EQ(grouped(1000), "1,000");
    EXPECT_EQ(grouped(20766), "20,766");
    EXPECT_EQ(grouped(1000005), "1,000,005");
}
