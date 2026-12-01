#include "day1.hpp"

#include <algorithm>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <vector>

int Day1::part1(std::string_view input) {
    int answer = 1;
    std::unordered_map<int, int> map;

    auto pipeline = input | std::views::split('\n') | std::views::transform([](auto&& line) {
                        return std::string_view(line.begin(), line.end());
                    })
                    | std::views::filter([](std::string_view sv) {
                          return !sv.empty();
                      })
                    | std::views::transform([](std::string_view sv) {
                          return std::stoi(std::string(sv));
                      });

    for (const auto& a : pipeline) {
        map[a]++;
    }

    std::vector<std::pair<int, int>> vec(map.begin(), map.end());
    std::sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    for (int i = 0; i < 3; i++) {
        answer *= vec.at(i).first;
    }

    return answer;
}

int Day1::part2(std::string_view input) {
    int answer = 1;
    std::unordered_map<int, int> map;

    auto pipeline = input | std::views::split('\n') | std::views::transform([](auto&& line) {
                        return std::string_view(line.begin(), line.end());
                    })
                    | std::views::filter([](std::string_view sv) {
                          return !sv.empty();
                      })
                    | std::views::transform([](std::string_view sv) {
                          return std::stoi(std::string(sv));
                      });

    for (const auto& a : pipeline) {
        map[a]++;
    }

    std::vector<std::pair<int, int>> vec(map.begin(), map.end());
    std::sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });

    for (int i = 0; i < 3; i++) {
        answer *= vec.at(i).first;
    }

    return answer;
}
