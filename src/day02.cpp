#include <aoc/aoc.hpp>

namespace {

class Day02 : public aoc::Day {
public:

    void run() override {
        auto test_part1_1 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part1_1.txt", parse);
        auto test_part1_2 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part1_2.txt", parse);
        auto test_part1_3 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part1_3.txt", parse);
        auto test_part1_4 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part1_4.txt", parse);

        auto test_part2_1 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part2_1.txt", parse);
        auto test_part2_2 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part2_2.txt", parse);
        auto test_part2_3 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part2_3.txt", parse);
        auto test_part2_4 = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/test_part2_4.txt", parse);
        auto input = aoc::parse_input<std::string>(std::string(INPUTS_DIR) + "/day_02/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 16, test_part1_1);
        aoc::check_test(part_1, 11, test_part1_2);
        aoc::check_test(part_1, 30, test_part1_3);
        aoc::check_test(part_1, 35, test_part1_4);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 32, test_part2_1);
        aoc::check_test(part_2, 33, test_part2_2);
        aoc::check_test(part_2, 55, test_part2_3);
        aoc::check_test(part_2, 103, test_part2_4);
        aoc::show_result(part_2, 2, input);
    }

private:

    static std::string parse(const std::vector<std::string>& lines) {
        return lines[0];
    }

    // PART 1

    static int64_t part_1(const std::string& program) {
        int64_t dist = 0;
        std::string pattern = "roygbv";
        int pos = 0;
        for (char waypoint : program) {
            int next_pos = pattern.find(waypoint);
            dist += next_pos <= pos ? 6 - (pos - next_pos) : next_pos - pos;
            pos = next_pos;
        }

        return dist;
    }

    // PART 2

    static int64_t part_2(const std::string& program) {
        int64_t dist = 0;
        std::string pattern = "roygbv";
        std::string ordered_pattern = "rvbgyo";
        int pos = 0;
        for (size_t i = 0; i < ordered_pattern.size(); i++) {
            int next_pos = pattern.find(ordered_pattern[i]);
            int n = std::count(program.begin(), program.end(), ordered_pattern[i]);
            if (n > 0) {
                int begin = next_pos <= pos ? 6 - (pos - next_pos) : next_pos - pos;
                dist += (n - 1) * 6 + begin;
                pos = next_pos;
            }
        }

        return dist;
    }
};

const bool registered = aoc::Days::add_day("day02", [] { return std::make_unique<Day02>();});

}