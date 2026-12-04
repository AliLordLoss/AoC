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

    std::map<int16_t, uint16_t> freq;
    int16_t num;

    while (file >> num) freq[num]++;

    file.close();

    std::vector<std::pair<int16_t, uint16_t>> sorted(freq.begin(), freq.end());

    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second;
        }
    );

    int32_t result = 1;
    for (uint8_t i = 0; i < 3; i++) result *= sorted[i].first;
    std::cout << result << std::endl;

    result = 1;
    for (uint8_t i = 0; i < 3; i++) result *= sorted[sorted.size() - i - 1].first;
    std:: cout << result << std::endl;

    return 0;
}

