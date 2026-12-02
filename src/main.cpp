#include <aoc/aoc.hpp>

int main(int argc, char* argv[]) {
    auto& days = aoc::Days::get_days();

    if (argc < 2) {
        std::cerr << "No day has been specified!\n";
        return EXIT_FAILURE;
    }

    if (std::string(argv[1]) == "all") {
        for (auto it = days.begin(); it != days.end(); it++) {
            std::cout << "_________" << it->first << "_________\n";
            it->second()->run();
        }

        return EXIT_SUCCESS;
    }

    auto day = days.find(argv[1]);

    if (day == days.end()) {
        std::cerr << argv[1] << " is not a correct day name!\n";
        return EXIT_FAILURE;
    }
    
    day->second()->run();

    return EXIT_SUCCESS;
}