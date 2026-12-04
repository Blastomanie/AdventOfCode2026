#include <aoc/aoc.hpp>
#include <set>

namespace {

class Day04 : public aoc::Day {
public:

    void run() override {
        auto test_part1 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_04/test_part1.txt", parse);
        auto test_part2 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_04/test_part2.txt", parse);
        auto input = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_04/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 16, test_part1);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 16, test_part2);
        aoc::show_result(part_2, 2, input);
    }

private:

    static std::vector<std::string> parse(const std::vector<std::string>& lines) {
        return lines;
    }

    // PART 1

    static bool check_pattern(const std::string& barcode, std::string pattern) {
        for (size_t j = 0; j < barcode.size(); j++) {
            if (pattern[j % pattern.size()] == '?') pattern[j % pattern.size()] = barcode[j];
            if (barcode[j] != pattern[j % pattern.size()] && barcode[j] != '?') return false;
        }

        return true;
    }

    static int64_t find_min_pattern(const std::string& barcode) {
        std::string pattern;
        for (size_t i = 0; i < barcode.size(); i++) {
            pattern += barcode[i];
            if (check_pattern(barcode, pattern)) return pattern.size();
        }

        return 0;
    }

    static int64_t part_1(const std::vector<std::string>& barcodes) {
        int64_t instructions = 0;
        for (const std::string& barcode : barcodes) {
            instructions += find_min_pattern(barcode);
        }

        return instructions;
    }

    // PART 2

    static int64_t part_2(const std::vector<std::string>& barcodes) {
        std::string barcode;
        for (const std::string& barcode_ : barcodes) {
            barcode += barcode_;
        }

        return find_min_pattern(barcode);
    }
};

const bool registered = aoc::Days::add_day("day04", [] { return std::make_unique<Day04>();});

}