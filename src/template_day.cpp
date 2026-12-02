#include <aoc/aoc.hpp>

namespace {

class DayXX : public aoc::Day {
public:

    void run() override {
        auto test = aoc::parse_input<##TYPE##>(std::string(INPUTS_DIR) + "/day_XX/test.txt", parse);
        auto input = aoc::parse_input<##TYPE##>(std::string(INPUTS_DIR) + "/day_XX/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 0, test);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 0, test);
        aoc::show_result(part_2, 2, input);
    }

    void run_animation() override {
        
    }

private:

    static void parse(const std::vector<std::string>& lines, ##TYPE##& output) {

    }

    // PART 1

    static ##OUTPUT_TYPE## part_1(##TYPE## input) {
        return 0;
    }

    // PART 2

    static ##OUTPUT_TYPE## part_2(##TYPE## input) {
        return 0;
    }
};

const bool registered = aoc::Days::add_day("template_day", [] { return std::make_unique<DayXX>();});

}