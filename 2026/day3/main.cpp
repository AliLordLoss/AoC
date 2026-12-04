#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>


int count_squares(std::vector<std::string> matrix, std::vector<int> candidates, int line_index, int top_right) {
    int count = 0;
    for (int candidate : candidates) {
        int bottom_line = line_index + top_right - candidate;
        if (bottom_line < matrix.size() && matrix[bottom_line][candidate] == '#' && matrix[bottom_line][top_right] == '#') {
            count++;
        }
    }
    return count;
}

int count_rotated_squares_with_size(std::vector<std::string> matrix, int i, int j, int size) {
    int count = 0;
    for (int k = 0; k < size; k++) {
        if (matrix[i][j + k] == '#' && matrix[i + size][j + size - k] == '#' && matrix[i + k][j + size] == '#' && matrix[i + size - k][j] == '#') {
            count ++;
        }
    }
    return count;
}

int count_rotated_squares(std::vector<std::string> matrix, int i, int j) {
    int count = 0;
    int max_size = std::min(matrix.size() - i, matrix[i].size() - j);
    for (int size = 1; size < max_size; size++) count += count_rotated_squares_with_size(matrix, i, j, size);
    return count;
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
    std::vector<std::string> matrix;
    std::vector<int> candidates;
    uint32_t result = 0;
    uint32_t rotated_result = 0;

    while (std::getline(file, line)) {
        matrix.push_back(line);
    }

    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {
            if (matrix[i][j] == '#') {
                result += count_squares(matrix, candidates, i, j);
                candidates.push_back(j);
            }
            if (j == matrix[i].size() - 1) candidates.clear();
            rotated_result += count_rotated_squares(matrix, i, j);
        }
    }

    std::cout << result << std::endl;
    std::cout << rotated_result << std::endl;
    
    file.close();
    return 0;
}

