#include "gtest/gtest.h"
#include "club.h"

TEST(EventParsing, ValidEvent1) {
    int id, time, table_id;
    std::string name;
    EXPECT_TRUE(string_to_operand(id, time, name, table_id, 3, "10:15 1 client_name"));
    EXPECT_EQ(1, id);
    EXPECT_EQ(615, time);
    EXPECT_EQ("client_name", name);
    EXPECT_EQ(0, table_id);
}

TEST(EventParsing, ValidEvent2) {
    int id, time, table_id;
    std::string name;
    EXPECT_TRUE(string_to_operand(id, time, name, table_id, 3, "11:30 2 user123 2"));
    EXPECT_EQ(2, id);
    EXPECT_EQ(690, time);
    EXPECT_EQ("user123", name);
    EXPECT_EQ(2, table_id);
}

TEST(EventParsing, InvalidNameWithUppercase) {
    int id, time, table_id;
    std::string name;
    EXPECT_FALSE(string_to_operand(id, time, name, table_id, 3, "10:00 1 Client"));
}

TEST(EventParsing, ExtraTokens) {
    int id, time, table_id;
    std::string name;
    EXPECT_FALSE(string_to_operand(id, time, name, table_id, 3, "10:00 1 client extra"));
}