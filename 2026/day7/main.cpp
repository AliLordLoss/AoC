#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <utility>


std::pair<int32_t, int32_t> locate(std::map<std::string, std::string> instructions, std::string id) {
    if (instructions[id].substr(0, 5) == "is at") {
        std::string coords = instructions[id].substr(6);
        auto comma = coords.find(',');
        return {std::stoi(coords.substr(0, comma)), std::stoi(coords.substr(comma + 1))};
    } else if (instructions[id].substr(0, 10) == "is between") {
        std::string points = instructions[id].substr(11);
        auto and_index = points.find("and");
        std::pair<int32_t, int32_t> first_point = locate(instructions, points.substr(0, and_index - 1));
        std::pair<int32_t, int32_t> second_point = locate(instructions, points.substr(and_index + 4));
        return {(first_point.first + second_point.first) / 2, (first_point.second + second_point.second) / 2};
    } else if (instructions[id].substr(0, 2) == "is") {
        auto from = instructions[id].find("from");
        std::string coords = instructions[id].substr(3, from - 1);
        std::string point = instructions[id].substr(from + 5);
        auto comma = coords.find(',');
        int32_t first = std::stoi(coords.substr(0, comma));
        int32_t second = std::stoi(coords.substr(comma + 1));
        std::pair<int32_t, int32_t> point_location = locate(instructions, point);
        return {point_location.first + first, point_location.second + second};
    } else {
        std::cerr << "PANIIIIIIC!" << '#' << instructions[id] << '#' << id << '#' << std::endl;
        throw -1; // Panic!
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./a.out <input_file>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
        return 1;
    }

    std::string line;
    std::map<std::string, std::string> instructions;
    while (std::getline(file, line)) {
        auto first_space = line.find(' ');
        instructions[line.substr(0, first_space)] = line.substr(first_space + 1);
    }
    
    file.close();

    std::cout << instructions["SHOVEL"] << std::endl;

    std::pair<int32_t, int32_t> location = locate(instructions, "SHOVEL");
    std::cout << location.first << ',' << location.second << std::endl;

    location = locate(instructions, "X");
    std::cout << location.first << ',' << location.second << std::endl;

    return 0;
}

