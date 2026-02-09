#include <club.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Exploitation: " << argv[0] << " <file_name>\n";
        return 1;
    }
    std::ifstream read(argv[1]);
    if (!read.is_open()) {
        std::cerr << "File open mistake: " << argv[1] << "\n";
        return 1;
    }
    return process_club_data(read, std::cout, std::cerr) ? 0 : 1;
}