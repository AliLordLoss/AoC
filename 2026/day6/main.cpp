#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <set>
#include <queue>
#include <utility>


int32_t find_corner(std::map<int32_t, std::set<int32_t>> connections) {
    for (auto node : connections) {
        if (node.second.size() == 2) return node.first;
    }
    throw -1; // Panic #1!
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

    std::map<int32_t, std::set<int32_t>> connections{};
    std::string line;
    while (std::getline(file, line)) {
        auto dash = line.find('-');
        int32_t left = std::stoi(line.substr(0, dash));
        line = line.substr(dash + 1);
        while (true) {
            auto comma = line.find(',');
            int32_t right = std::stoi(line.substr(0, comma));
            connections[left].insert(right);
            connections[right].insert(left);
            if (comma == std::string::npos) break;
            line = line.substr(comma + 1);
        }
    }
    
    file.close();

    int32_t corner = find_corner(connections);

    std::map<int32_t, std::pair<int8_t, int8_t>> coordinates = { {corner, {0, 0}} };
    std::queue<int32_t> queue;
    for (auto node : connections[corner]) queue.push(node);
    bool horizontal = true;
    while (!queue.empty()) {
        int32_t current = queue.front();
        queue.pop();
        auto it = coordinates.find(current);
        if (it != coordinates.end()) continue; // already seen!

        std::set<int32_t> parents{};
        for (auto node : connections[current]) {
            it = coordinates.find(node);
            if (it == coordinates.end()) {
                queue.push(node);
            } else {
                parents.insert(node);
            }
        }
        if (parents.size() == 1) {
            if (coordinates[*parents.begin()].first == 0 && coordinates[*parents.begin()].second == 0) {
                if (horizontal) {
                    coordinates[current] = {0, 1};
                    horizontal = false;
                } else {
                    coordinates[current] = {1, 0};
                }
            } else if (coordinates[*parents.begin()].first == 0) {
                coordinates[current] = {0, coordinates[*parents.begin()].second + 1};
            } else if (coordinates[*parents.begin()].second == 0) {
                coordinates[current] = {coordinates[*parents.begin()].first + 1, 0};
            } else {
                throw -2; // Panic #2!
            }
        } else if (parents.size() == 2) {
            int8_t first = 0, second = 0;
            for (auto node : parents) {
                if (coordinates[node].first > first) first = coordinates[node].first;
                if (coordinates[node].second > second) second = coordinates[node].second;
            }
            coordinates[current] = {first, second};
        } else {
            throw -3; // Panic #3!
        }
    }

    std::array<std::array<int32_t, 40>, 40> mesh {};
    for (const auto& [id, coord] : coordinates) {
        mesh[coord.first][coord.second] = id;
    }

    // for (int i = 0; i < 40; i++) {
    //     for (int j = 0; j < 40; j++)
    //         std::cout << mesh[i][j] << ' ';
    //     std::cout << '\n';
    // }
    std::cout << mesh[20][20] << std::endl;
    std::cout << (int) coordinates[1].first << ':' << (int) coordinates[1].second << std::endl;
    std::cout << (int) coordinates[2].first << ':' << (int) coordinates[2].second << std::endl;
    std::cout << (int) coordinates[3].first << ':' << (int) coordinates[3].second << std::endl;
    std::cout << (int) coordinates[2026].first << ':' << (int) coordinates[2026].second << std::endl;

    return 0;
}

