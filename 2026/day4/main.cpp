#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <array>


int8_t count_unique_chars(std::string line) {
    // 0 for r, 1 for o, 2 for y, 3 for g, 4 for b, and 5 for v, paired with the map below it
    std::array<bool, 6> seen_chars{};
    std::map<int8_t, char> char_codes{
        {0, 'r'}, {1, 'o'}, {2, 'y'}, {3, 'g'}, {4, 'b'}, {5, 'v'}
    };

    int8_t result = 0;
    for (int i = 0; i < line.size(); i++) {
        if (line[i] == '?') continue;

        for (int j = 0; j < 6; j++) {
            if (line[i] == char_codes[j] && !seen_chars[j]) {
                result++;
                seen_chars[j] = true;
                break;
            }
        }
    }
    return result ? result : 1; // minimum cost can't be lower than 1!
}

bool can_be_printed_with_size(std::string line, int size) {
    for (int i = 0; i < size; i++) {
        char first_seen = '?';
        for (int j = i; j < line.size(); j += size) {
            if (line[j] == '?') continue;
            if (first_seen == '?') {
                first_seen = line[j];
            } else if (first_seen != line[j]) {
                return false;
            }
        }
    }
    return true;
}

int calc_cost(std::string line) {
    int8_t min_cost = count_unique_chars(line);
    for (int i = min_cost; i < line.size(); i++) {
        if (can_be_printed_with_size(line, i)) return i;
    }
    return line.size();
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

    uint32_t result = 0;
    std::string line;
    std::string concatenated_line = "";
    while (std::getline(file, line)) {
        result += calc_cost(line);
        concatenated_line += line;
    }
    std::cout << result << std::endl;
    std::cout << calc_cost(concatenated_line) << std::endl;
    
    file.close();

    return 0;
}

