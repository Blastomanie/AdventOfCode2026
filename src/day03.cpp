#include <aoc/aoc.hpp>

namespace {

class Day03 : public aoc::Day {
public:

    void run() override {
        auto test_part1_1 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part1_1.txt", parse);
        auto test_part1_2 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part1_2.txt", parse);
        auto test_part1_3 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part1_3.txt", parse);
        auto test_part1_4 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part1_4.txt", parse);

        auto test_part2_1 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part2_1.txt", parse);
        auto test_part2_2 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part2_2.txt", parse);
        auto test_part2_3 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/test_part2_3.txt", parse);
        auto input = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_03/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 1, test_part1_1);
        aoc::check_test(part_1, 2, test_part1_2);
        aoc::check_test(part_1, 5, test_part1_3);
        aoc::check_test(part_1, 30, test_part1_4);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 1, test_part2_1);
        aoc::check_test(part_2, 6, test_part2_2);
        aoc::check_test(part_2, 196, test_part2_3);
        aoc::show_result(part_2, 2, input);
    }

private:

    static std::vector<std::string> parse(const std::vector<std::string>& lines) {
        return lines;
    }

    // PART 1

    static int64_t count_squares(const std::vector<std::string>& grid, size_t start_i, size_t start_j) {
        int64_t squares = 0;
        for (size_t i = 1; i < grid.size(); i++) {
            if (start_i + i >= grid.size() || start_j + i >= grid[0].size()) break;
            if (grid[start_i][start_j + i] == '#' && grid[start_i + i][start_j] == '#' && grid[start_i + i][start_j + i] == '#') squares++;
        }

        return squares;
    }

    static int64_t part_1(const std::vector<std::string>& grid) {
        int64_t squares = 0;
        for (size_t i = 0; i < grid.size(); i++) {
            for (size_t j = 0; j < grid[i].size(); j++) {
                if (grid[i][j] == '.') continue;
                squares += count_squares(grid, i, j);
            }
        }

        return squares;
    }

    // PART 2

    static int64_t count_all_squares(const std::vector<std::string>& grid, size_t start_i, size_t start_j) {
        int64_t squares = 0;
        for (int i = start_i; i < (int) grid.size(); i++) {
            for (int j = start_j + 1; j < (int) grid[i].size(); j++) {
                if (grid[i][j] == '.') continue;
                int width = j - start_j;
                int height = i - start_i;
                if (i + width < (int) grid.size() && j - height - width >= 0) {
                    if (grid[i + width][j - height] == '#' && grid[i + width - height][j - height - width] == '#') squares++;
                }
            }
        }

        return squares;
    }

    static int64_t part_2(const std::vector<std::string>& grid) {
        int64_t squares = 0;
        for (size_t i = 0; i < grid.size(); i++) {
            for (size_t j = 0; j < grid[i].size(); j++) {
                if (grid[i][j] == '.') continue;
                squares += count_all_squares(grid, i, j);
            }
        }

        return squares;
    }
};

const bool registered = aoc::Days::add_day("day03", [] { return std::make_unique<Day03>();});

}