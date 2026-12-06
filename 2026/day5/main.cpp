#include <iostream>
#include <set>
#include <stdexcept>
#include <algorithm>


int32_t apply_button(int32_t init_value, int8_t button) {
    std::string tmp_str;
    int32_t octal, ten_power, tmp_int;
    switch(button) {
        // [2]
        case 0:
            return init_value * 10 + 2;
        // [*6]
        case 1:
            return init_value * 6;
        // [0->9]
        case 2:
            tmp_str = std::to_string(init_value);
            std::replace(tmp_str.begin(), tmp_str.end(), '0', '9');
            return std::stoi(tmp_str);
        // [/2]
        case 3:
            return init_value / 2;
        // [5]
        case 4:
            return init_value * 10 + 5;
        // [1->9]
        case 5:
            tmp_str = std::to_string(init_value);
            std::replace(tmp_str.begin(), tmp_str.end(), '1', '9');
            return std::stoi(tmp_str);
        // [oct]
        case 6:
            octal = 0;
            ten_power = 1;
            tmp_int = init_value;
            while (tmp_int) {
                octal += (tmp_int % 8) * ten_power;
                tmp_int /= 8;
                ten_power *= 10;
            }
            return octal;
        // [bksp]
        case 7:
            tmp_int = init_value / 10;
            ten_power = 1;
            while (tmp_int) {
                ten_power *= 10;
                tmp_int /= 10;
            }
            return init_value ? init_value % ten_power : 0;
        // [*7]
        case 8:
            return init_value * 7;
        // panic o_O
        default:
            throw std::invalid_argument("Unexpected button!");
    }
}

int32_t calculate_result_of_buttons(int buttons, int8_t button_count) {
    if (button_count > 3 || button_count < 1)
        throw std::invalid_argument("Button count should be either 1, 2 or 3!");

    int8_t first = buttons / 100;
    int8_t second = (buttons / 10) % 10;
    int8_t third = buttons % 10;

    // apply_button will panic if 9 is seen, return a number that is surely available!
    if (first == 9 || second == 9 || third == 9) return 0;
 
    int8_t buttons_arr[3] = {first, second, third};
    int32_t tmp = 0;
    for (int i = 3 - button_count; i < 3; i++) {
        tmp = apply_button(tmp, buttons_arr[i]);
    }

    return tmp;
}

int32_t return_number_if_not_seen(int32_t number, std::set<int32_t>& seen) {
    auto it = seen.find(number);
    if (it == seen.end()) {
        // number not seen yet
        seen.insert(number);
        return number;
    }
    return 0; // number already seen, shouldn't be added again
}

uint32_t dfs(std::set<int32_t>& seen, int32_t root) {
    // too big, skip
    if (root > 9999) return 0;

    auto it = seen.find(root);
    // already seen, skip
    if (it != seen.end()) return 0;

    // mark as seen
    seen.insert(root);

    uint32_t result = 0;
    // [2]
    result += dfs(seen, root * 10 + 2);
    // [*6]
    result += dfs(seen, root * 6);
    // [0->9]
    std::string tmp_str = std::to_string(root);
    std::replace(tmp_str.begin(), tmp_str.end(), '0', '9');
    result += dfs(seen, std::stoi(tmp_str));
    // [/2]
    result += dfs(seen, root / 2);
    // [5]
    result += dfs(seen, root * 10 + 5);
    // [1->9]
    tmp_str = std::to_string(root);
    std::replace(tmp_str.begin(), tmp_str.end(), '1', '9');
    result += dfs(seen, std::stoi(tmp_str));
    // [oct]
    int32_t octal = 0, ten_power = 1, tmp_int = root;
    while(tmp_int) {
        octal += (tmp_int % 8) * ten_power;
        tmp_int /= 8;
        ten_power *= 10;
    }
    result += dfs(seen, octal);
    // [bksp]
    tmp_int = root / 10;
    ten_power = 1;
    while (tmp_int) {
        ten_power *= 10;
        tmp_int /= 10;
    }
    result += dfs(seen, root % ten_power);
    // [*7]
    result += dfs(seen, root * 7);
    
    // add the root itself and return
    return result + root;
}

int main(int argc, char *argv[]) {
    int32_t result = 0;
    std::set<int32_t> seen{0};

    for (int i = 0; i < 999; i++) {
        // consider i as a 3 digit number from 000 to 999
        // each digit represents a button press, buttons are numbered 0 to 8
        // if a number contains the digit 9 it is skipped
        int32_t number = calculate_result_of_buttons(i, 3);
        result += return_number_if_not_seen(number, seen);
        if (i < 100) {
            number = calculate_result_of_buttons(i, 2);
            result += return_number_if_not_seen(number, seen);
        }
        if (i < 10) {
            number = calculate_result_of_buttons(i, 1);
            result += return_number_if_not_seen(number, seen);
        }
    }

    std::cout << result << std::endl;

    seen = {};
    std::cout << dfs(seen, 0) << std::endl;

    return 0;
}

