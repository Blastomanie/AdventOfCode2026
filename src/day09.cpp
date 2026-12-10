#include <aoc/aoc.hpp>
#include <set>

namespace {

class Day09 : public aoc::Day {
public:

    void run() override {
        auto test_1 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_09/test.txt", parse);
        auto test_2 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_09/test2.txt", parse);
        auto test_3 = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_09/test3.txt", parse);
        auto input = aoc::parse_input<std::vector<std::string>>(std::string(INPUTS_DIR) + "/day_09/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 290521, test_1);
        aoc::check_test(part_1, 50104, test_2);
        aoc::check_test(part_1, 1853455, test_3);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, 662985, test_1);
        aoc::check_test(part_2, 2663193, test_3);
        aoc::show_result(part_2, 2, input);
    }

private:

    static std::vector<std::string> parse(const std::vector<std::string>& lines) {
        return lines;
    }

    // PART 1

    inline static const std::map<char, std::set<aoc::Dir>> trace_dir {
        {'#', {}},
        {'.', {aoc::Dir::North, aoc::Dir::West, aoc::Dir::South, aoc::Dir::East}},
        {'|', {aoc::Dir::North, aoc::Dir::South}},
        {'-', {aoc::Dir::East, aoc::Dir::West}},
        {'F', {aoc::Dir::East, aoc::Dir::South}},
        {'7', {aoc::Dir::West, aoc::Dir::South}},
        {'L', {aoc::Dir::East, aoc::Dir::North}},
        {'J', {aoc::Dir::West, aoc::Dir::North}}
    };

    inline static const std::map<char, int64_t> trace_cost {
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13}
    };

    static bool is_a_possible_trace(const std::set<aoc::Dir>& trace_dirs, const std::set<aoc::Dir>& possible_dirs, const std::set<aoc::Dir>& forced_dir) {
        for (const aoc::Dir& dir : forced_dir) {
            if (trace_dirs.find(dir) == trace_dirs.end()) return false;
        }

        for (const aoc::Dir& dir : trace_dirs) {
            if (possible_dirs.find(dir) == possible_dirs.end()) return false;
        }

        return true;
    }

    static std::vector<char> get_possible_traces(const std::vector<std::string>& grid, aoc::Vector2 coords) {
        std::set<aoc::Dir> available_dirs;
        std::set<aoc::Dir> forced_dirs;
        if (coords.y > 0) {
            const std::set<aoc::Dir>& dirs = trace_dir.at(grid[coords.y - 1][coords.x]);
            if (dirs.find(aoc::Dir::South) != dirs.end() && grid[coords.y - 1][coords.x] != '.') forced_dirs.emplace(aoc::Dir::North);
            if (dirs.find(aoc::Dir::South) != dirs.end()) available_dirs.emplace(aoc::Dir::North);
        }
        if (coords.y < (int64_t) grid.size() - 1) {
            const std::set<aoc::Dir>& dirs = trace_dir.at(grid[coords.y + 1][coords.x]);
            if (dirs.find(aoc::Dir::North) != dirs.end() && grid[coords.y + 1][coords.x] != '.') forced_dirs.emplace(aoc::Dir::South);
            if (dirs.find(aoc::Dir::North) != dirs.end()) available_dirs.emplace(aoc::Dir::South);
        }
        if (coords.x > 0) {
            const std::set<aoc::Dir>& dirs = trace_dir.at(grid[coords.y][coords.x - 1]);
            if (dirs.find(aoc::Dir::East) != dirs.end() && grid[coords.y][coords.x - 1] != '.') forced_dirs.emplace(aoc::Dir::West);
            if (dirs.find(aoc::Dir::East) != dirs.end()) available_dirs.emplace(aoc::Dir::West);
        }
        if (coords.x < (int64_t) grid[coords.y].size() - 1) {
            const std::set<aoc::Dir>& dirs = trace_dir.at(grid[coords.y][coords.x + 1]);
            if (dirs.find(aoc::Dir::West) != dirs.end() && grid[coords.y][coords.x + 1] != '.') forced_dirs.emplace(aoc::Dir::East);
            if (dirs.find(aoc::Dir::West) != dirs.end()) available_dirs.emplace(aoc::Dir::East);
        }

        std::vector<char> possible_traces;
        for (const auto& [name, dirs] : trace_dir) {
            if (name == '.' || name == '#') continue;
            if (is_a_possible_trace(dirs, available_dirs, forced_dirs)) possible_traces.push_back(name);
        }

        return possible_traces;
    }

    static bool repair_obvious_traces(std::vector<std::string>& grid) {
        bool is_modified;
        do {
            is_modified = false;
            for (size_t i = 0; i < grid.size(); i++) {
                for (size_t j = 0; j < grid[i].size(); j++) {
                    if (grid[i][j] != '.') continue;
                    std::vector<char> possible_traces = get_possible_traces(grid, aoc::Vector2(j, i));
                    if (possible_traces.size() == 1) {
                        grid[i][j] = possible_traces[0];
                        is_modified = true;
                        if (check_loop(grid, aoc::Vector2(j, i), *trace_dir.at(grid[i][j]).begin()) && !is_grid_completed(grid)) return false;
                    }
                }
            }
        } while (is_modified);

        return true;
    }

    static int64_t calculate_time(const std::vector<std::string>& grid) {
        int64_t time = 0;
        for (int i = 0; i < (int) grid.size(); i++) {
            for (int j = 0; j < (int) grid[i].size(); j++) {
                if (grid[i][j] != '.' && grid[i][j] != '#') {
                    time += (1 + i + j * 1000) * trace_cost.at(grid[i][j]);
                }
            }
        }
 
        return time;
    }

    static int64_t part_1(std::vector<std::string> grid) {
        repair_obvious_traces(grid);
        return calculate_time(grid);
    }

    // PART 2

    static bool check_loop(const std::vector<std::string>& grid, const aoc::Vector2& start, aoc::Dir start_dir) {
        aoc::Vector2 next = start + start_dir;
        while (next != start) {
            if (grid[next.y][next.x] == '.') return false;
            for (const auto& dir : trace_dir.at(grid[next.y][next.x])) {
                if (dir != aoc::get_opposite_dir(start_dir)) {
                    start_dir = dir;
                    break;
                }
            }
            next += start_dir;
        }

        return true;
    }

    static bool is_grid_completed(const std::vector<std::string>& grid) {
        for (const std::string& line : grid) {
            if (line.find('.') != std::string::npos) return false;
        }

        return true;
    }

    static bool repair_grid(std::vector<std::string>& grid) {
        if (!repair_obvious_traces(grid)) return false;
        if (is_grid_completed(grid)) return true;

        for (size_t i = 0; i < grid.size(); i++) {
            for (size_t j = 0; j < grid[i].size(); j++) {
                if (grid[i][j] != '.') continue;
                for (const char& possible_trace : get_possible_traces(grid, aoc::Vector2(j, i))) {
                    std::vector<std::string> copied_grid(grid);
                    copied_grid[i][j] = possible_trace;
                    if (check_loop(copied_grid, aoc::Vector2(j, i), *trace_dir.at(possible_trace).begin()) && !is_grid_completed(copied_grid)) continue;;
                    if (repair_grid(copied_grid)) {
                        grid = copied_grid;
                        return true;
                    }   
                }
                return false;
            }
        }

        return false;
    }

    static int64_t part_2(std::vector<std::string> grid) {
        repair_grid(grid);
        return calculate_time(grid);
    }
};

const bool registered = aoc::Days::add_day("day09", [] { return std::make_unique<Day09>();});

}