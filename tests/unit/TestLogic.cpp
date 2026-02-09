#include "gtest/gtest.h"
#include "club.h"

TEST(BusinessLogic, IdTwoCheckValid) {
    std::unordered_map<std::string, Client> clients;
    std::vector<Table> tables(2);
    tables[0].is_occupied = true;
    tables[0].client_name = "client1";
    tables[1].is_occupied = false;
    clients["client1"] = Client("client1", 540);
    clients["client2"] = Client("client2", 550);
    
    std::string error_msg;
    EXPECT_TRUE(id_two_check("client2", 2, clients, tables, error_msg));
    EXPECT_EQ("", error_msg);
}

TEST(BusinessLogic, IdTwoCheckUnknownClient) {
    std::unordered_map<std::string, Client> clients;
    std::vector<Table> tables(1);
    tables[0].is_occupied = false;
    
    std::string error_msg;
    EXPECT_FALSE(id_two_check("unknown", 1, clients, tables, error_msg));
    EXPECT_EQ("ClientUnknown", error_msg);
}

TEST(BusinessLogic, IdThreeCheckFreeTableExists) {
    std::unordered_map<std::string, Client> clients;
    std::vector<Table> tables(2);
    tables[0].is_occupied = true;
    tables[1].is_occupied = false;
    clients["client2"] = Client("client2", 550);
    
    std::string error_msg;
    EXPECT_FALSE(id_three_check("client2", clients, tables, error_msg));
    EXPECT_EQ("ICanWaitNoLonger!", error_msg);
}