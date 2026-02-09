#include "gtest/gtest.h"
#include "club.h"
#include <sstream>

TEST(Integration, FullDayWorkflow) {
    std::stringstream input, output, error;
    input << "2\n09:00 21:00\n500\n"
          << "09:00 1 client1\n"
          << "09:15 2 client1 1\n"
          << "10:00 1 client2\n"
          << "10:30 4 client1\n";
    
    bool result = process_club_data(input, output, error);
    
    EXPECT_TRUE(result);
    EXPECT_EQ("", error.str());
    
    std::string out_str = output.str();
    
    EXPECT_NE(std::string::npos, out_str.find("09:00"));
    EXPECT_NE(std::string::npos, out_str.find("09:00 1 client1"));
    EXPECT_NE(std::string::npos, out_str.find("09:15 2 client1 1"));
    EXPECT_NE(std::string::npos, out_str.find("10:00 1 client2"));
    EXPECT_NE(std::string::npos, out_str.find("10:30 4 client1"));
    EXPECT_NE(std::string::npos, out_str.find("21:00 11 client2"));
    EXPECT_NE(std::string::npos, out_str.find("21:00"));
    
    EXPECT_NE(std::string::npos, out_str.find("1 1000 01:15"));
    EXPECT_NE(std::string::npos, out_str.find("2 0 00:00"));
}

TEST(Integration, ErrorTimeOrder) {
    std::stringstream input, output, error;
    input << "1\n10:00 20:00\n300\n"
          << "10:30 1 client1\n"
          << "10:15 1 client2\n";
    
    bool result = process_club_data(input, output, error);
    
    EXPECT_FALSE(result);
    EXPECT_EQ("10:15 1 client2\n", error.str());
    
    std::string out_str = output.str();
    EXPECT_NE(std::string::npos, out_str.find("10:00"));
    EXPECT_NE(std::string::npos, out_str.find("10:30 1 client1"));
}