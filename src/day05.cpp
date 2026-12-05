#include <aoc/aoc.hpp>
#include <set>
#include <numeric>

namespace {

class Day05 : public aoc::Day {
public:

    void run() override {
        auto test = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_05/test.txt", parse);
        auto input = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_05/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 4268, test);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 35332647, test);
        aoc::show_result(part_2, 2, input);
    }

private:

    static std::vector<std::string> parse(const std::vector<std::string>& lines) {
        return aoc::split_to_vector(lines[0], ' ', aoc::to_string);
    }

    // PART 1

    static int64_t make_operation(int64_t A, const std::string& B) {
        if (B.find('*') != std::string::npos) {
            return A * aoc::to_int64(B.substr(2, 1));
        } else if (B.find('/') != std::string::npos) {
            return A / aoc::to_int64(B.substr(2, 1));
        } else if (B.find("->") != std::string::npos) {
            std::string A_str = std::to_string(A);
            std::replace(A_str.begin(), A_str.end(), B[1], B[4]);
            return aoc::to_int64(A_str);
        } else if (B == "[oct]") {
            int64_t A_oct = 0;
            int64_t i = 1;
            while (A > 0) {
                A_oct += (A % 8) * i;
                A /= 8;
                i *= 10;
            }

            return A_oct;
        } else if (B == "[bksp]") {
            return A / 10;
        } else {
            return A * 10 + aoc::to_int64(B.substr(1, 1));
        }
    }

    static int64_t part_1(const std::vector<std::string>& buttons) {
        std::set<int64_t> nums;
        for (size_t i = 0; i < buttons.size(); i++) {
            nums.emplace(make_operation(0, buttons[i]));
            for (size_t j = 0; j < buttons.size(); j++) {
                nums.emplace(make_operation(make_operation(0, buttons[i]), buttons[j]));
                for (size_t k = 0; k < buttons.size(); k++) {
                    nums.emplace(make_operation(make_operation(make_operation(0, buttons[i]), buttons[j]), buttons[k]));
                }
            }
        }

        return std::accumulate(nums.begin(), nums.end(), 0);
    }

    // PART 2

    static void get_any_unique_numbers(std::set<int64_t>& nums, const std::vector<std::string>& buttons, int64_t num) {
        for (const std::string& button : buttons) {
            int64_t n_num = make_operation(num, button);
            if (n_num <= 9999 && nums.emplace(n_num).second) {
                get_any_unique_numbers(nums, buttons, n_num);
            }
        }
    }

    static int64_t part_2(const std::vector<std::string>& buttons) {
        std::set<int64_t> nums;
        get_any_unique_numbers(nums, buttons, 0);
        return std::accumulate(nums.begin(), nums.end(), 0);
    }
};

const bool registered = aoc::Days::add_day("day05", [] { return std::make_unique<Day05>();});

}