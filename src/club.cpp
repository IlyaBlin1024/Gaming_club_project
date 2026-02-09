#include <club.h>

bool is_valid_hhmm(const std::string& s, int &time) {
    if (s.length() != 5 || s[2] != ':')
        return false;
    
    if (!std::isdigit(s[0]) || !std::isdigit(s[1]) ||
        !std::isdigit(s[3]) || !std::isdigit(s[4]))
        return false;
    
    int hours = (s[0] - '0') * 10 + (s[1] - '0');
    int minutes = (s[3] - '0') * 10 + (s[4] - '0');
    time = hours * 60 + minutes;
    
    return hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59;
}

bool string_to_time(const std::string& input, int& open_time, int& close_time) {
    std::string op_time, cl_time;
    std::istringstream in(input);
    if (!(in >> op_time >> cl_time) || !in.eof()) return 0;
    if (!is_valid_hhmm(op_time, open_time) || !is_valid_hhmm(cl_time, close_time)) return 0;
    if (close_time <= open_time) return 0;
    return 1;
}

bool get_club_info (std::istream &read, int &table_amount, int &open_time, int &close_time, int &cost_table) {
    std::string line;
    if (!std::getline(read, line)) {
        std::cerr << line << "\n";
        return 0;
    }
    std::istringstream ss1(line);
    if (!(ss1 >> table_amount && ss1.eof() && table_amount > 0)) {
        std::cerr << line <<"\n";
        return 0;
    }
    if (!std::getline(read, line)) {
        std::cerr << line << "\n";
        return 0;
    }
    if (!string_to_time(line, open_time, close_time)) {
        std::cerr << line <<"\n";
        return 0;
    }
    if (!std::getline(read, line)) {
        std::cerr << line << "\n";
        return 0;
    }
    std::istringstream ss2(line);
    if (!(ss2 >> cost_table && ss2.eof() && cost_table > 0)) {
        std::cerr << line <<"\n";
        return 0;
    }
    return 1;
}

void print_time(int minutes) {
    int hours = (minutes / 60) % 24;
    int mins = minutes % 60;
    std::cout << std::setw(2) << std::setfill('0') << hours << ":"
              << std::setw(2) << std::setfill('0') << mins;
}

bool string_to_operand(int &id, int &time, std::string &name, int &table_id, 
                       int table_amount, const std::string &input) {
    std::istringstream ss(input);
    std::string time_str;
    if (!(ss >> time_str >> id)) return 0;
    if (!is_valid_hhmm(time_str, time)) return 0;
    if (id < 1 || id > 4) return 0;
    if (!(ss >> name)) return 0;
    for (char c : name) {
        if (!(std::isdigit(c) || 
              (c >= 'a' && c <= 'z') || 
              c == '_' || c == '-')) {
            return 0;
        }
    }
    if (id == 2) {
        if (!(ss >> table_id) || table_id < 1 || table_id > table_amount) {
            return 0;
        }
    } else table_id = 0;
    std::string extra;
    if (ss >> extra) return 0;
    return 1;
}

bool id_one_check(int time, int open_time, int close_time, const std::string &name, 
                  const std::unordered_map<std::string, Client> &clients, int &error_time, std::string &error_msg) {
    if (time < open_time || time >= close_time) {
        error_time = time;
        error_msg = "NotOpenYet";
        return 0;
    }
    if (clients.find(name) != clients.end()) {
        error_time = time;
        error_msg = "YouShallNotPass";
        return 0;
    }
    return 1;
}

bool id_two_check(const std::string &name, int table_id, const std::unordered_map<std::string, Client> &clients,
                  std::vector<Table> &tables, std::string &error_msg) {
    if (clients.find(name) == clients.end()) {
        error_msg = "ClientUnknown";
        return 0;
    }
    if (tables[table_id - 1].is_occupied) {
        error_msg = "PlaceIsBusy";
        return 0;
    }
    return 1;
}

bool id_three_check(const std::string &name, const std::unordered_map<std::string, Client> &clients,
                    const std::vector<Table> &tables, std::string &error_msg) {
    auto it = clients.find(name);
    if (it == clients.end()) {
        error_msg = "ClientUnknown";
        return 0;
    }
    if (it->second.table != 0) {
        error_msg = "ClientUnknown";
        return 0;
    }
    for (const auto& table : tables) {
        if (!table.is_occupied) {
            error_msg = "ICanWaitNoLonger!";
            return 0;
        }
    }
    
    return 1;
}

bool id_four_check(const std::string &name, const std::unordered_map<std::string, Client> &clients, std::string &error_msg) {
    if (clients.find(name) == clients.end()) {
        error_msg = "ClientUnknown";
        return 0;
    }
    return 1;
}

void free_table_and_assign_to_waiting(int time, int table_num, std::vector<Table> &tables, 
                                      std::unordered_map<std::string, Client> &clients,
                                      std::queue<std::string> &waiting_queue, int cost_per_hour) {
    if (table_num <= 0 || table_num > static_cast<int>(tables.size()) || 
        !tables[table_num - 1].is_occupied) {
        return;
    }
    
    int duration = time - tables[table_num - 1].start_time;
    tables[table_num - 1].total_time += duration;
    int hours = (duration + 59) / 60;
    tables[table_num - 1].revenue += hours * cost_per_hour;
    
    tables[table_num - 1].is_occupied = false;
    std::string old_client = tables[table_num - 1].client_name;
    tables[table_num - 1].client_name = "";
    
    if (!waiting_queue.empty()) {
        std::string next_client = waiting_queue.front();
        waiting_queue.pop();
        tables[table_num - 1].is_occupied = 1;
        tables[table_num - 1].client_name = next_client;
        tables[table_num - 1].start_time = time;
        clients[next_client].table = table_num;
        print_time(time);
        std::cout << " 12 " << next_client << " " << table_num << "\n";
    }
}

void handle_id_two(int time, const std::string &name, int table_id, std::unordered_map<std::string, Client> &clients,
                   std::vector<Table> &tables, std::queue<std::string> &waiting_queue, int cost_per_hour) {
    auto it = clients.find(name);
    if (it == clients.end()) return;
    int old_table = it->second.table;
    if (old_table != 0 && old_table <= static_cast<int>(tables.size()) && old_table != table_id) {
        free_table_and_assign_to_waiting(time, old_table, tables, clients, waiting_queue, cost_per_hour);
    }
    tables[table_id - 1].is_occupied = 1;
    tables[table_id - 1].client_name = name;
    tables[table_id - 1].start_time = time;
    it->second.table = table_id;
}

void handle_id_four(int time, const std::string &name, std::unordered_map<std::string, Client> &clients,
                    std::vector<Table> &tables, std::queue<std::string> &waiting_queue, int cost_per_hour) {
    auto it = clients.find(name);
    if (it == clients.end()) return;
    int table_num = it->second.table;
    if (table_num != 0 && table_num <= static_cast<int>(tables.size())) {
        free_table_and_assign_to_waiting(time, table_num, tables, clients, waiting_queue, cost_per_hour);
    }
    clients.erase(it);
}

void generate_final_events(int close_time, std::unordered_map<std::string, Client> &clients,
                           std::vector<Table> &tables, std::queue<std::string> &waiting_queue, int cost_per_hour) {
    std::set<std::string> all_clients_set;
    std::queue<std::string> temp_queue = waiting_queue;
    while (!temp_queue.empty()) {
        all_clients_set.insert(temp_queue.front());
        temp_queue.pop();
    }
    for (const auto& pair : clients) {
        all_clients_set.insert(pair.first);
    }
    for (const auto& name : all_clients_set) {
        auto it = clients.find(name);
        if (it == clients.end()) continue;
        int table_num = it->second.table;
        if (table_num != 0 && table_num <= static_cast<int>(tables.size())) {
            int duration = close_time - tables[table_num - 1].start_time;
            tables[table_num - 1].total_time += duration;
            int hours = (duration + 59) / 60;
            tables[table_num - 1].revenue += hours * cost_per_hour;
        }
        print_time(close_time);
        std::cout << " 11 " << name << "\n";
    }
    clients.clear();
    while (!waiting_queue.empty()) waiting_queue.pop();
    for (auto& table : tables) {
        table.is_occupied = 0;
        table.client_name = "";
    }
}

bool handle_all_ids (std::istream &read, std::string &line, int table_amount, int open_time, int close_time, 
                     int cost_table, std::unordered_map<std::string, Client> &clients, std::vector<Table> &tables, 
                     std::queue<std::string> &waiting_queue) {
    int last_event_time = -1;
    while (std::getline(read, line)) {
        if (line.empty()) continue;
        int id = 0, time = 0, table_id = 0;
        std::string name;
        if (!string_to_operand(id, time, name, table_id, table_amount, line)) {
            std::cerr << line << "\n";
            return 0;
        }
        if (last_event_time != -1 && time < last_event_time) {
            std::cerr << line << "\n";
            return 0;
        }
        last_event_time = time;
        if (id != 1) {
            if (time < open_time || time >= close_time) {
                std::cerr << line << "\n";
                return 0;
            }
        }
        std::cout << line << "\n";
        if (id == 1) {
            int error_time = 0;
            std::string error_msg;
            if (id_one_check(time, open_time, close_time, name, clients, error_time, error_msg)) {
                clients[name] = Client(name, time);
            } else {
                print_time(error_time);
                std::cout << " 13 " << error_msg << "\n";
            }
        } else if (id == 2) {
            std::string error_msg;
            if (id_two_check(name, table_id, clients, tables, error_msg)) {
                handle_id_two(time, name, table_id, clients, tables, waiting_queue, cost_table);
            } else {
                print_time(time);
                std::cout << " 13 " << error_msg << "\n";
            }
        } else if (id == 3) {
            std::string error_msg;
            if (id_three_check(name, clients, tables, error_msg)) {
                if (static_cast<int>(waiting_queue.size()) > table_amount) {
                    print_time(time);
                    std::cout << " 11 " << name << "\n";
                    clients.erase(name);
                } else {
                    waiting_queue.push(name);
                    clients[name].table = 0;
                }
            } else {
                print_time(time);
                std::cout << " 13 " << error_msg << "\n";
            }
        } else if (id == 4) {
            std::string error_msg;
            if (id_four_check(name, clients, error_msg)) {
                handle_id_four(time, name, clients, tables, waiting_queue, cost_table);
            } else {
                print_time(time);
                std::cout << " 13 " << error_msg << "\n";
            }
        } else {
            std::cerr << line << "\n";
            return 0;
        }
    }
    return 1;
}

bool process_club_data(std::istream& input, std::ostream& output, std::ostream& error) {
    StreamRedirector redirector(output, error);
    
    try {
        int table_amount = 0, open_time = 0, close_time = 0, cost_table = 0;
        if (!get_club_info(input, table_amount, open_time, close_time, cost_table)) {
            return 0;
        }
        print_time(open_time);
        std::cout << "\n";
        std::vector<Table> tables(table_amount);
        std::unordered_map<std::string, Client> clients;
        std::queue<std::string> waiting_queue;
        std::string line;
        if (!handle_all_ids(input, line, table_amount, open_time, close_time, 
                           cost_table, clients, tables, waiting_queue)) {
            return 0;
        }
        generate_final_events(close_time, clients, tables, waiting_queue, cost_table);
        print_time(close_time);
        std::cout << "\n";
        for (int i = 0; i < table_amount; ++i) {
            int hours = tables[i].total_time / 60;
            int minutes = tables[i].total_time % 60;
            std::cout << (i + 1) << " " << tables[i].revenue << " "
                      << std::setw(2) << std::setfill('0') << hours << ":"
                      << std::setw(2) << std::setfill('0') << minutes << "\n";
        }
        return 1;
    } catch (...) {
        return 0;
    }
}