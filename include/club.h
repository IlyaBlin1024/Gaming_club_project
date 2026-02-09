#ifndef CLUB_H
#define CLUB_H
#pragma once

#include <iostream>
#include <fstream>
#include <iomanip>

#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <set>

class StreamRedirector {
    std::streambuf* orig_cout_buf;
    std::streambuf* orig_cerr_buf;
public:
    StreamRedirector(std::ostream& new_cout, std::ostream& new_cerr) {
        orig_cout_buf = std::cout.rdbuf(new_cout.rdbuf());
        orig_cerr_buf = std::cerr.rdbuf(new_cerr.rdbuf());
    }
    ~StreamRedirector() {
        std::cout.rdbuf(orig_cout_buf);
        std::cerr.rdbuf(orig_cerr_buf);
    }
    StreamRedirector(const StreamRedirector&) = delete;
    StreamRedirector& operator=(const StreamRedirector&) = delete;
};

struct Table 
{
    bool is_occupied;
    std::string client_name;
    int start_time;
    int total_time;
    int revenue;

    Table() : is_occupied(false), client_name(""), start_time(0), total_time(0), revenue(0) {}
};

struct Client 
{
    std::string name;
    int arrival_time;
    int table;

    Client() : name(""), arrival_time(0), table(0) {}
    
    Client(const std::string& n, int t) : name(n), arrival_time(t), table(0) {}
};

bool is_valid_hhmm(const std::string& s, int &time);
bool string_to_time(const std::string& input, int& open_time, int& close_time);
bool get_club_info (std::istream &read, int &table_amount, int &open_time, int &close_time, int &cost_table);
void print_time(int minutes);
bool string_to_operand(int &id, int &time, std::string &name, int &table_id, int table_amount, const std::string &input);
bool id_one_check(int time, int open_time, int close_time, const std::string &name, 
                  const std::unordered_map<std::string, Client> &clients, int &error_time, std::string &error_msg);
bool id_two_check(const std::string &name, int table_id, const std::unordered_map<std::string, Client> &clients,
                  std::vector<Table> &tables, std::string &error_msg);
bool id_three_check(const std::string &name, const std::unordered_map<std::string, Client> &clients,
                    const std::vector<Table> &tables, std::string &error_msg);
bool id_four_check(const std::string &name, const std::unordered_map<std::string, Client> &clients, std::string &error_msg);
void free_table_and_assign_to_waiting(int time, int table_num, std::vector<Table> &tables, std::unordered_map<std::string, Client> &clients,
                                      std::queue<std::string> &waiting_queue, int cost_per_hour);
void handle_id_two(int time, const std::string &name, int table_id, std::unordered_map<std::string, Client> &clients,
                   std::vector<Table> &tables, std::queue<std::string> &waiting_queue, int cost_per_hour);
void handle_id_four(int time, const std::string &name, std::unordered_map<std::string, Client> &clients,
                    std::vector<Table> &tables, std::queue<std::string> &waiting_queue, int cost_per_hour);
void generate_final_events(int close_time, std::unordered_map<std::string, Client> &clients,
                           std::vector<Table> &tables, std::queue<std::string> &waiting_queue, int cost_per_hour);
bool handle_all_ids (std::istream &read, std::string &line, int table_amount, int open_time, int close_time, 
                     int cost_table, std::unordered_map<std::string, Client> &clients, std::vector<Table> &tables, 
                     std::queue<std::string> &waiting_queue);
bool process_club_data(std::istream& input, std::ostream& output, std::ostream& error);

#endif