#include <aoc/aoc.hpp>
#include <Eigen/Dense>

namespace {

class Day07 : public aoc::Day {
public:

    void run() override {
        auto test = aoc::parse_input<std::map<std::string, location_instructions_t>>(std::string(INPUTS_DIR) + "/day_07/test.txt", parse_p1);
        auto input_p1 = aoc::parse_input<std::map<std::string, location_instructions_t>>(std::string(INPUTS_DIR) + "/day_07/input.txt", parse_p1);
        auto input_p2 = aoc::parse_input<std::vector<location_instructions_t>>(std::string(INPUTS_DIR) + "/day_07/input.txt", parse_p2);
        
        // PART 1 

        aoc::check_test(part_1, aoc::Vector2(10185, 13797), test);
        aoc::show_result(part_1, 1, input_p1);

        // PART 2

        aoc::show_result(part_2, 2, input_p2);
    }

private:

    struct location_instructions_t {
        aoc::Vector2 coords;
        std::string ref;
        std::vector<std::string> from;
    };

    // PART 1 (First idea)

    static std::map<std::string, location_instructions_t> parse_p1(const std::vector<std::string>& lines) {
        std::map<std::string, location_instructions_t> output;
        for (std::string line : lines) {
            location_instructions_t instruction;
            std::string name = line.substr(0, line.find(" "));
            if (line.find("from") != std::string::npos) {
                std::pair<int64_t, int64_t> x = aoc::split_to_pair(line.substr(line.find("is ") + 3, line.find("from") - line.find("is ") - 4), ',', aoc::to_int64);
                std::string from = line.substr(line.find("from ") + 5);
                instruction.coords = aoc::Vector2(x.first, x.second);
                instruction.from.push_back(from);
            } else if (line.find("at") != std::string::npos) {
                std::pair<int64_t, int64_t> x = aoc::split_to_pair(line.substr(line.find("at ") + 3), ',', aoc::to_int64);
                instruction.coords = aoc::Vector2(x.first, x.second);
            } else {
                std::string a = line.substr(line.find("between ") + 8, line.find("and") - line.find("between ") - 9);
                std::string b = line.substr(line.find("and ") + 4);
                instruction.from = {a, b};
            }

            output[name] = instruction;
        }

        return output;
    }

    static aoc::Vector2 get_position(const std::map<std::string, location_instructions_t>& location_instructions, const std::string& start) {
        const location_instructions_t& instruction = location_instructions.at(start);

        if (instruction.from.empty()) {
            return instruction.coords;
        } else if (instruction.from.size() == 1) {
            return instruction.coords + get_position(location_instructions, instruction.from[0]);
        } else {
            return (get_position(location_instructions, instruction.from[0]) + get_position(location_instructions, instruction.from[1])) / 2;
        }
    }

    static aoc::Vector2 part_1(const std::map<std::string, location_instructions_t>& location_instructions) {
        return get_position(location_instructions, "SHOVEL");
    }

    // PART 2 (solving equations)

    static std::vector<location_instructions_t> parse_p2(const std::vector<std::string>& lines) {
        std::vector<location_instructions_t> location_instructions;
        for (const std::string& line : lines) {
            location_instructions_t instruction;
            instruction.ref = line.substr(0, line.find(" "));
            if (line.find("from") != std::string::npos) {
                std::pair<int64_t, int64_t> x = aoc::split_to_pair(line.substr(line.find("is ") + 3, line.find("from") - line.find("is ") - 4), ',', aoc::to_int64);
                std::string from = line.substr(line.find("from ") + 5);
                instruction.coords = aoc::Vector2(x.first, x.second);
                instruction.from.push_back(from);
            } else if (line.find("at") != std::string::npos) {
                std::pair<int64_t, int64_t> x = aoc::split_to_pair(line.substr(line.find("at ") + 3), ',', aoc::to_int64);
                instruction.coords = aoc::Vector2(x.first, x.second);
            } else {
                std::string a = line.substr(line.find("between ") + 8, line.find("and") - line.find("between ") - 9);
                std::string b = line.substr(line.find("and ") + 4);
                instruction.from = {a, b};
            }

            location_instructions.push_back(instruction);
        }

        return location_instructions;
    }

    static std::map<std::string, int> get_ids(const std::vector<location_instructions_t>& location_instructions) {
        std::map<std::string, int> ids;
        for (const location_instructions_t& location : location_instructions) {
            ids.try_emplace(location.ref, ids.size());
            for (const std::string& from_location : location.from) {
                ids.try_emplace(from_location, ids.size());
            }
        }

        return ids;
    }

    // To redo without Eigen...
    static std::map<std::string, aoc::Vector2> get_positions(const std::vector<location_instructions_t>& location_instructions) {
        std::map<std::string, int> ids = get_ids(location_instructions);
        Eigen::MatrixXd equations = Eigen::MatrixXd::Zero(location_instructions.size(), ids.size());
        Eigen::MatrixXd constants = Eigen::MatrixXd::Zero(location_instructions.size(), 2);

        for (size_t i = 0; i < location_instructions.size(); i++) {
            if (location_instructions[i].from.size() == 0) {
                equations(i, ids[location_instructions[i].ref]) = 1.0;

                constants(i, 0) = location_instructions[i].coords.x;
                constants(i, 1) = location_instructions[i].coords.y;
            } else if (location_instructions[i].from.size() == 1) {
                equations(i, ids[location_instructions[i].ref]) = 1.0;
                equations(i, ids[location_instructions[i].from[0]]) = -1.0;

                constants(i, 0) = location_instructions[i].coords.x;
                constants(i, 1) = location_instructions[i].coords.y;
            } else {
                equations(i, ids[location_instructions[i].ref]) = 2.0;
                equations(i, ids[location_instructions[i].from[0]]) = -1.0;
                equations(i, ids[location_instructions[i].from[1]]) = -1.0;

                constants(i, 0) = 0.0;
                constants(i, 1) = 0.0;
            }
        }

        Eigen::MatrixXd solutions = equations.colPivHouseholderQr().solve(constants);

        std::map<std::string, aoc::Vector2> positions;
        for (const auto& [name, id] : ids) {
            positions[name] = aoc::Vector2(solutions(id, 0), solutions(id, 1));
        }

        return positions;
    }

    static aoc::Vector2 part_2(const std::vector<location_instructions_t>& location_instructions) {
        std::map<std::string, aoc::Vector2> pos = get_positions(location_instructions); 
        return pos["X"];
    }
};

const bool registered = aoc::Days::add_day("day07", [] { return std::make_unique<Day07>();});

}