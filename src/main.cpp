#include <aoc/aoc.hpp>

int main(int argc, char* argv[]) {
    auto& days = aoc::Days::get_days();

    if (argc < 2) {
        std::cerr << "No day has been specified!\n";
        std::cerr << "Usage: " << argv[0] << " <dayXX|all>\n";
        return EXIT_FAILURE;
    }

    if (std::string(argv[1]) == "all") {
        for (const auto& [day_name, day] : days) {
            std::cout << "_________" << day_name << "_________\n";
            day()->run();
        }

        return EXIT_SUCCESS;
    }

    auto it = days.find(argv[1]);

    if (it == days.end()) {
        std::cerr << argv[1] << " is not a correct day name!\n";
        return EXIT_FAILURE;
    }
    
    auto day = it->second;
    day()->run();

    return EXIT_SUCCESS;
}