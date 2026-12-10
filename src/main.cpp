#include "day.hpp"
#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"
#include "day4.hpp"
#include "day5.hpp"
#include "day6.hpp"

#include <filesystem>
#include <fstream>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>

void solve(int dayNum);
void solvePart(int dayNum, int partNum);
std::unique_ptr<IDay> createDay(int dayNum);
std::string loadInput(int dayNum);

int main(int argc, char* argv[]) {
    int dayNum, partNum;

    switch (argc) {
        case 2: // single day argument
            try {
                dayNum = std::stoi(argv[1]);
            } catch (const std::invalid_argument& e) {
                std::println("Unknown or invalid day.");
                return 1;
            }

            solve(dayNum);
            break;
        case 3: // day and part arguments
            try {
                dayNum = std::stoi(argv[1]);
            } catch (const std::invalid_argument& e) {
                std::println("Unknown or invalid day.");
                return 1;
            }

            try {
                partNum = std::stoi(argv[2]);
            } catch (const std::invalid_argument& e) {
                std::println("Unknown or invalid part.");
                return 1;
            }

            if (partNum < 1 || partNum > 2) {
                std::println("Part number must be 1 or 2.");
                return 1;
            }

            solvePart(dayNum, partNum);
            break;
        default:
            std::println("Usage: ./aoc2026 day [part]");
            break;
    }

    return 0;
}

void solve(int dayNum) {
    auto day = createDay(dayNum);
    std::string input = loadInput(dayNum);

    std::println("Part 1 Answer: {}", day->part1(input));
    std::println("Part 2 Answer: {}", day->part2(input));
}

void solvePart(int dayNum, int partNum) {
    auto day = createDay(dayNum);
    std::string input = loadInput(dayNum);

    switch (partNum) {
        case 1:
            std::println("Part 1 Answer: {}", day->part1(input));
            break;
        case 2:
            std::println("Part 2 Answer: {}", day->part2(input));
            break;
    }
}

std::unique_ptr<IDay> createDay(int dayNum) {
    switch (dayNum) {
        case 1:
            return std::make_unique<Day1>();
            break;
        case 2:
            return std::make_unique<Day2>();
            break;
        case 3:
            return std::make_unique<Day3>();
            break;
        case 4:
            return std::make_unique<Day4>();
            break;
        case 5:
            return std::make_unique<Day5>();
            break;
        case 6:
            return std::make_unique<Day6>();
            break;
        default:
            throw std::invalid_argument("Invalid day number.");
    }
}

std::string loadInput(int dayNum) {
    std::filesystem::path path = "input/day" + std::to_string(dayNum) + "/input.txt";
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Couldn't open file: " + path.string());
    }

    std::ostringstream ss;
    ss << file.rdbuf();

    std::string input = ss.str();
    input.erase(input.find_last_not_of("\r\n") + 1);

    return input;
}
