#include "day2.hpp"

#include <algorithm>
#include <vector>

int Day2::part1(std::string_view input) {
    int answer = 0;
    std::vector<char> waypoints{'r', 'o', 'y', 'g', 'b', 'v'};
    unsigned int pos = 0;

    // strip newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    for (const auto& c : input) {
        if (waypoints[pos] == c) {
            answer++;
            pos++;
            if (pos > waypoints.size() - 1) {
                pos = 0;
            }
        }

        while (waypoints[pos] != c) {
            answer++;
            pos++;
            if (pos > waypoints.size() - 1) {
                pos = 0;
            }
        }
    }

    return answer;
}

int Day2::part2(std::string_view input) {
    int answer = 0;
    std::vector<char> waypoints{'r', 'o', 'y', 'g', 'b', 'v'};
    std::vector<char> red{'r', 'v', 'b', 'g', 'y', 'o'};
    std::vector<char> orange{'o', 'r', 'v', 'b', 'g', 'y'};
    std::vector<char> yellow{'y', 'o', 'r', 'v', 'b', 'g'};
    std::vector<char> green{'g', 'y', 'o', 'r', 'v', 'b'};
    std::vector<char> blue{'b', 'g', 'y', 'o', 'r', 'v'};
    std::vector<char> violet{'v', 'b', 'g', 'y', 'o', 'r'};
    unsigned int pos = 0;

    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);
    std::vector<char> program(input.begin(), input.end());

    // handle the first case sepratly since we always want to start with the furthest distance from r
    for (const auto& c : red) {
        auto it = std::find(program.begin(), program.end(), c);

        if (it != program.end()) {
            std::iter_swap(it, program.begin());
            break; // if we found our swap break out of the loop
        }
    }

    for (unsigned int i = 1; i < program.size(); i++) {
        std::vector<char> current_vec;
        switch (program[i - 1]) {
            case 'r':
                current_vec = red;
                break;
            case 'o':
                current_vec = orange;
                break;
            case 'y':
                current_vec = yellow;
                break;
            case 'g':
                current_vec = green;
                break;
            case 'b':
                current_vec = blue;
                break;
            case 'v':
                current_vec = violet;
                break;
        }

        for (const auto& c : current_vec) {
            auto it = std::find(program.begin() + i, program.end(), c);
            if (it != program.end()) {
                std::iter_swap(it, program.begin() + i);
                break; // if we found our swap break out of the loop
            }
        }
    }

    for (const auto& c : program) {
        if (waypoints[pos] == c) {
            answer++;
            pos++;
            if (pos > waypoints.size() - 1) {
                pos = 0;
            }
        }

        while (waypoints[pos] != c) {
            answer++;
            pos++;
            if (pos > waypoints.size() - 1) {
                pos = 0;
            }
        }
    }

    return answer;
}
