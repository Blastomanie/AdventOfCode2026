#include <aoc/aoc.hpp>
#include <set>

namespace {

class Day06 : public aoc::Day {
public:

    void run() override {
        auto test = aoc::parse_input<std::map<int64_t, std::set<int64_t>>>(std::string(INPUTS_DIR) + "/day_06/test.txt", parse);
        auto input = aoc::parse_input<std::map<int64_t, std::set<int64_t>>>(std::string(INPUTS_DIR) + "/day_06/input.txt", parse);
        
        // PART 1 

        aoc::check_test(part_1, 6, test);
        aoc::show_result(part_1, 1, input);

        // PART 2

        aoc::check_test(part_2, aoc::Vector2(12, 22), test, 7, aoc::Vector2(11, 20), aoc::Vector2(10, 22), aoc::Vector2(12, 20));
        aoc::show_result(part_2, 2, input, 2026, aoc::Vector2(47, 30), aoc::Vector2(29, 59), aoc::Vector2(56, 35));
    }

private:

    static std::map<int64_t, std::set<int64_t>> parse(const std::vector<std::string>& lines) {
        std::map<int64_t, std::set<int64_t>> instructions;

        for (const std::string& line : lines) {
            std::pair<std::string, std::string> light_connections = aoc::split_to_pair(line, '-', aoc::to_string);
            std::vector<int64_t> connections = aoc::split_to_vector(light_connections.second, ',', aoc::to_int64);
            for (int64_t connection : connections) {
                instructions[aoc::to_int64(light_connections.first)].emplace(connection);
                instructions[connection].emplace(aoc::to_int64(light_connections.first));
            }
        }

        return instructions;
    }

    // PART 1

    static int64_t find_corner(const std::map<int64_t, std::set<int64_t>>& instructions) {
        for (auto light_instructions : instructions) {
            if (light_instructions.second.size() == 2) return light_instructions.first;
        }

        return 0;
    }

    static void erase_connection(std::map<int64_t, std::set<int64_t>>& instructions, int64_t l1, int64_t l2) {
        instructions[l1].erase(l2);
        instructions[l2].erase(l1);
    }

    static std::vector<std::vector<int64_t>> generate_grid(std::map<int64_t, std::set<int64_t>>& instructions) {
        int64_t size = sqrt(instructions.size());
        int64_t light_corner = find_corner(instructions);
        int64_t next_row_light = *instructions.at(light_corner).begin();
        std::vector<std::vector<int64_t>> grid(size, std::vector<int64_t>(size, 0));

        // Create the grid corner
        // Li Lk X X ...
        // Lj X  X X ...
        // X  X  X X ...
        // .............
        
        grid[0][0] = light_corner;
        grid[0][1] = next_row_light;
        erase_connection(instructions, light_corner, next_row_light);
        next_row_light = *instructions.at(light_corner).begin();
        grid[1][0] = next_row_light;
        erase_connection(instructions, light_corner, next_row_light);

        // Create the upper triangular grid
        // L11 L12 ....    L1n
        // L21 ... L2n-1   X
        // L31 ... L3n-2 X X
        // .................
        for (int i = 2; i < size; i++) {
            const std::set<int64_t>& connections = instructions.at(grid[0][i - 1]);
            for (auto light_it = connections.begin(); light_it != connections.end(); light_it++) {
                if (instructions.at(*light_it).size() <= 3) {
                    grid[0][i] = *light_it;
                    erase_connection(instructions, grid[0][i - 1], *light_it);
                    break;
                }
            }

            for (int j = 0; j < i; j++) {
                int64_t next_light = *instructions.at(grid[j][i - 1 - j]).begin();
                grid[j + 1][i - 1 - j] = next_light;
                erase_connection(instructions, grid[j][i - 1 - j], next_light);
                erase_connection(instructions, grid[j + 1][i - 2 - j], next_light);
            }
        }

        // Add the lower triangular grid
        for (int i = 0; i < size; i++) {
            for (int j = size - 1; j > i; j--) {
                int64_t next_light = *instructions.at(grid[j][size - j + i - 1]).begin();
                grid[j][size - j + i] = next_light;
                erase_connection(instructions, grid[j][size - j + i - 1], next_light);
                erase_connection(instructions, grid[j - 1][size - j + i], next_light);
            }
        }

        return grid;
    }

    static int64_t part_1(std::map<int64_t, std::set<int64_t>> instructions) {
        std::vector<std::vector<int64_t>> grid = generate_grid(instructions);

        return grid[grid.size() / 2][grid.size() / 2];
    }

    // PART 2

    static std::vector<std::vector<int64_t>> rotate(const std::vector<std::vector<int64_t>>& grid) {
        std::vector<std::vector<int64_t>> rotated(grid.size(), std::vector<int64_t>(grid.size(), 0));
        for (size_t i = 0; i < grid.size(); i++) {
            for (size_t j = 0; j < grid.size(); j++) {
                rotated[i][j] = grid[grid.size() - j - 1][i];
            }
        }

        return rotated;
    }

    static aoc::Vector2 find(const std::vector<std::vector<int64_t>>& grid, int64_t number) {
        for (int i = 0; i < (int) grid.size(); i++) {
            for (int j = 0; j < (int) grid.size(); j++) {
                if (grid[i][j] == number) return {i, j};
            }
        }

        return {-1, -1};
    }

    static aoc::Vector2 part_2(std::map<int64_t, std::set<int64_t>> instructions, int64_t light_id, const aoc::Vector2& real_l1, const aoc::Vector2& real_l2, const aoc::Vector2& real_l3) {
        std::vector<std::vector<int64_t>> grid = generate_grid(instructions);
        aoc::Vector2 light_1 = find(grid, 1);
        aoc::Vector2 light_2 = find(grid, 2);
        aoc::Vector2 light_3 = find(grid, 3);

        for (int i = 0; i < 4; i++) {
            if (light_2 - light_1 == real_l2 - real_l1 && light_3 - light_1 == real_l3 - real_l1 && light_3 - light_2 == real_l3 - real_l2) break;
            grid = rotate(grid);
            light_1 = find(grid, 1);
            light_2 = find(grid, 2);
            light_3 = find(grid, 3);
        }

        aoc::Vector2 light_id_coords = find(grid, light_id) - light_1 + real_l1;

        return light_id_coords;
    }
};

const bool registered = aoc::Days::add_day("day06", [] { return std::make_unique<Day06>();});

}