#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>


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

    std::map<char, std::map<char, uint8_t>> distances = {
        {'r', {
            {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}, {'r', 6}
        }},
        {'o', {
            {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}, {'r', 5}, {'o', 6}
        }},
        {'y', {
            {'g', 1}, {'b', 2}, {'v', 3}, {'r', 4}, {'o', 5}, {'y', 6}
        }},
        {'g', {
            {'b', 1}, {'v', 2}, {'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}
        }},
        {'b', {
            {'v', 1}, {'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}
        }},
        {'v', {
            {'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}
        }}
    };

    char curr = 'r';
    char next;
    uint32_t dist = 0;
    while (file >> next) {
        dist += distances[curr][next];
        curr = next;
    }
    file.close();

    std::cout << dist << std::endl;

    return 0;
}

