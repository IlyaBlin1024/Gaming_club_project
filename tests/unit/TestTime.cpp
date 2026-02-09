#include "gtest/gtest.h"
#include "club.h"

TEST(TimeValidation, ValidTimeFormat) {
    int time_val;
    EXPECT_TRUE(is_valid_hhmm("09:30", time_val));
    EXPECT_EQ(570, time_val);
}

TEST(TimeValidation, Midnight) {
    int time_val;
    EXPECT_TRUE(is_valid_hhmm("00:00", time_val));
    EXPECT_EQ(0, time_val);
}

TEST(TimeValidation, LastMinuteOfDay) {
    int time_val;
    EXPECT_TRUE(is_valid_hhmm("23:59", time_val));
    EXPECT_EQ(1439, time_val);
}

TEST(TimeValidation, InvalidHours24) {
    int time_val;
    EXPECT_FALSE(is_valid_hhmm("24:00", time_val));
}

TEST(TimeValidation, InvalidMinutes60) {
    int time_val;
    EXPECT_FALSE(is_valid_hhmm("09:60", time_val));
}

TEST(TimeValidation, MissingColon) {
    int time_val;
    EXPECT_FALSE(is_valid_hhmm("0930", time_val));
}