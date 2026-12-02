#include <aoc/aoc.hpp>

namespace {

class Day01 : public aoc::Day {
public:

    void run() override {
        auto test = aoc::parse_input<std::vector<int64_t>>(std::string(INPUTS_DIR) + "/day_01/test.txt", parse);
        auto input = aoc::parse_input<std::vector<int64_t>>(std::string(INPUTS_DIR) + "/day_01/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 186276, test);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 193050, test);
        aoc::show_result(part_2, 2, input);
    }

private:

    static std::vector<int64_t> parse(const std::vector<std::string>& lines) {
        std::vector<int64_t> output;
        for (std::string line : lines) {
            output.push_back(aoc::to_int64(line));
        }

        return output;
    }

    static std::vector<std::pair<int64_t, int64_t>> get_ids_count_in_order(std::vector<int64_t>& ids) {
        std::vector<std::pair<int64_t, int64_t>> ids_count_in_order;
        std::sort(ids.begin(), ids.end());
        for (size_t i = 0; i < ids.size(); i++) {
            int j = std::count(ids.begin(), ids.end(), ids[i]);
            ids_count_in_order.push_back({ids[i], j});
            i += j - 1;
        }

        return ids_count_in_order;
    }

    // PART 1

    static int64_t part_1(std::vector<int64_t> ids) {
        std::vector<std::pair<int64_t, int64_t>> ids_count_in_order = get_ids_count_in_order(ids);

        std::sort(ids_count_in_order.begin(), ids_count_in_order.end(), [](auto &left, auto &right) {
            return left.second > right.second;
        });

        return ids_count_in_order[0].first * ids_count_in_order[1].first * ids_count_in_order[2].first;
    }

    // PART 2

    static int64_t part_2(std::vector<int64_t> ids) {
        std::vector<std::pair<int64_t, int64_t>> ids_count_in_order = get_ids_count_in_order(ids);

        std::sort(ids_count_in_order.begin(), ids_count_in_order.end(), [](auto &left, auto &right) {
            return left.second < right.second;
        });

        return ids_count_in_order[0].first * ids_count_in_order[1].first * ids_count_in_order[2].first;
    }
};

const bool registered = aoc::Days::add_day("day01", [] { return std::make_unique<Day01>();});

}