#include "day3.hpp"

#include <cstddef>
#include <ranges>
#include <vector>

int Day3::part1(std::string_view input) {
    int answer = 0;

    // strip trailing newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    std::vector<std::vector<char>> grid
        = input | std::views::split('\n') | std::ranges::to<std::vector<std::vector<char>>>();

    // loops through each character in our grid, checks if we have a tree, finds the next tree in
    // the row, calculates the gap between them, and then checks if the corresponding bottom corners
    // based on the gap are also trees forming a complete square.
    for (size_t row = 0; row < grid.size(); row++) {
        for (size_t col = 0; col < grid[row].size(); col++) {
            if (grid[row][col] == '#') {
                for (size_t i = col + 1; i < grid[row].size(); i++) {
                    if (grid[row][i] == '#') {
                        int gap = i - col;
                        if (!(static_cast<size_t>(row + gap) > grid.size() - 1)) {
                            if (grid[row + gap][col] == '#' && grid[row + gap][i] == '#') {
                                answer++;
                            }
                        }
                    }
                }
            }
        }
    }

    return answer;
}

int Day3::part2(std::string_view input) {
    int answer = 0;

    // strip trailing newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    std::vector<std::vector<char>> grid
        = input | std::views::split('\n') | std::ranges::to<std::vector<std::vector<char>>>();

    const int height = static_cast<int>(grid.size());

    // lambda to make bounds and tree checking easier
    auto isTree = [&](int row, int column) {
        return row >= 0 && row < height && column >= 0
               && column < static_cast<int>(grid[row].size()) && grid[row][column] == '#';
    };

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < static_cast<int>(grid[row].size()); col++) {
            if (grid[row][col] == '#') {
                for (int i = 1; row + i < height; i++) {
                    // regular squares
                    if (isTree(row, col + i) && isTree(row + i, col) && isTree(row + i, col + i)) {
                        answer++;
                    }

                    // rotated squares
                    for (int j = 1; j < i; j++) {
                        if (isTree(row + j, col + i - j) && isTree(row + i - j, col - j)
                            && isTree(row + i, col + i - j * 2)) {
                            answer++;
                        }
                    }
                }
            }
        }
    }

    return answer;
}
