#include <aoc/aoc.hpp>

namespace {

class Day08 : public aoc::Day {
public:

    void run() override {
        auto test = aoc::parse_input<password_params_t>(std::string(INPUTS_DIR) + "/day_08/test.txt", parse);
        auto input = aoc::parse_input<password_params_t>(std::string(INPUTS_DIR) + "/day_08/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, "dceacbed", test);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, "edebcaac", test);
        aoc::show_result(part_2, 2, input);
    }

private:

    struct password_params_t {
        std::string seed;
        int64_t start;
        int64_t length;
    };

    static password_params_t parse(const std::vector<std::string>& lines) {
        return {
            lines[0].substr(lines[0].find(":") + 2),
            aoc::to_int64(lines[1].substr(lines[1].find(":") + 2)),
            aoc::to_int64(lines[2].substr(lines[2].find(":") + 2))
        };
    }

    // PART 1

    static std::string part_1(const password_params_t& password_params) {
        std::string password = password_params.seed;
        size_t i = 0;
        while ((int64_t) password.size() < password_params.start + password_params.length) {
            std::string step = password.substr(i, i + 1);
            std::reverse(step.begin(), step.end());
            password += step;
            i++;
        }

        return password.substr(password_params.start - 1, password_params.length);
    }

    // PART 2 (triangular number)
    
    static char get_character(const std::string& seed, int64_t i) {
        if (i < (int64_t) seed.size()) return seed[i];

        int64_t n = (-1 + sqrt(1 + 8 * (i - seed.size()))) / 2 + 1;
        return get_character(seed, 2 * (n - 1) - i + seed.size() + n * (n - 1) / 2);
    }

    static std::string part_2(const password_params_t& password_params) {
        std::string password;
        for (int i = 0; i < password_params.length; i++) {
            password += get_character(password_params.seed, 100000000000000 + password_params.start + i - 1);
        }

        return password;
    }
};

const bool registered = aoc::Days::add_day("day08", [] { return std::make_unique<Day08>();});

}