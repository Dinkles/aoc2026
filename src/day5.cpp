#include "day5.hpp"

#include <algorithm>
#include <numeric>
#include <queue>
#include <ranges>
#include <string_view>
#include <unordered_set>
#include <vector>

std::vector<int> toDigits(int current) {
    std::vector<int> digits;

    if (current == 0) {
        digits.push_back(0);
    } else {
        while (current != 0) {
            digits.push_back(current % 10);
            current /= 10;
        }
        std::reverse(digits.begin(), digits.end());
    }
    return digits;
}

int toNum(std::vector<int>& digits) {
    int num = 0;

    for (const auto digit : digits) {
        num *= 10;
        num += digit;
    }

    return num;
}

int append(int current, int num) {
    if (current == 0) {
        return num;
    }

    current *= 10;
    current += num;

    return current;
}

int multiply(int current, int num) {
    return current * num;
}

int divide(int current, int num) {
    return current / num;
}

int swap(int current, int a, int b) {
    std::vector<int> digits = toDigits(current);

    std::replace(digits.begin(), digits.end(), a, b);

    int num = toNum(digits);

    return num;
}

int octal(int current) {
    if (current < 8) {
        return current;
    }

    std::vector<int> octal;

    while (current != 0) {
        octal.push_back(current % 8);
        current /= 8;
    }

    std::reverse(octal.begin(), octal.end());
    int num = toNum(octal);

    return num;
}

int backspace(int current) {
    return current / 10;
}

int parseButton(int current, std::string_view button) {
    // only append and swap start with a number
    if (button.at(0) >= '0' && button.at(0) <= '9') {
        if (button.length() == 1) { // append
            // part2 addition to make sure operation doesn't go past 4 digits
            if (current > 999) {
                return current;
            }
            int num = button.at(0) - '0';
            return append(current, num);
        } else { // swap
            int numA = button.at(0) - '0';
            int numB = button.back() - '0';
            return swap(current, numA, numB);
        }
    } else if (button.at(0) == '*') { // multiply
        int num = std::stoi(std::string(button.begin() + 1, button.end()));
        int newCurrent = multiply(current, num);
        // part2 addition to make sure operation doesn't go past 4 digits
        if (newCurrent > 9999) {
            return current;
        } else {
            return newCurrent;
        }
    } else if (button.at(0) == '/') { // divide
        int num = std::stoi(std::string(button.begin() + 1, button.end()));
        return divide(current, num);
    } else if (button.at(0) == 'o') { // octal
        int newCurrent = octal(current);
        // part2 addition to make sure operation doesn't go past 4 digits
        if (newCurrent > 9999) {
            return current;
        } else {
            return newCurrent;
        }
    } else { // only button left is backspace
        return backspace(current);
    }
}

int Day5::part1(std::string_view input) {
    // strip trailing newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    std::vector<std::string> buttons = input | std::views::filter([](char c) {
                                           return c != '[' && c != ']';
                                       })
                                       | std::views::split(' ')
                                       | std::ranges::to<std::vector<std::string>>();

    std::unordered_set<int> results;

    for (const auto& button1 : buttons) {
        int firstPress = parseButton(0, button1);

        for (const auto& button2 : buttons) {
            int secondPress = parseButton(firstPress, button2);

            for (const auto& button3 : buttons) {
                int thirdPress = parseButton(secondPress, button3);
                results.insert(thirdPress);
            }
        }
    }

    return std::reduce(results.begin(), results.end());
}

int Day5::part2(std::string_view input) {
    // strip trailing newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    std::vector<std::string> buttons = input | std::views::filter([](char c) {
                                           return c != '[' && c != ']';
                                       })
                                       | std::views::split(' ')
                                       | std::ranges::to<std::vector<std::string>>();

    std::unordered_set<int> results;
    std::queue<int> queue;

    // start our search with 0
    results.insert(0);
    queue.push(0);

    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();

        for (const auto& button : buttons) {
            int next = parseButton(current, button);

            if (results.insert(next).second) {
                queue.push(next);
            }
        }
    }

    return std::reduce(results.begin(), results.end());
}
