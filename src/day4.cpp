#include "day4.hpp"

#include <print>
#include <ranges>
#include <vector>

int Day4::part1(std::string_view input) {
    int answer = 0;

    // strip trailing newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    std::vector<std::vector<char>> barcodes
        = input | std::views::split('\n') | std::ranges::to<std::vector<std::vector<char>>>();

    for (const auto& barcode : barcodes) {
        bool found = true;
        for (int chunkSize = 1; chunkSize < static_cast<int>(barcode.size()); chunkSize++) {
            auto chunk = std::vector<char>(barcode.begin(), barcode.begin() + chunkSize);
            auto rest = std::vector<char>(barcode.begin(), barcode.end());
            int chunkPosition = 0;
            found = true;

            int i = 0;
            while (i < static_cast<int>(rest.size())) {
                if (chunk[chunkPosition] == rest[i]) {
                    chunkPosition++;
                    if (chunkPosition >= static_cast<int>(chunk.size())) {
                        chunkPosition = 0;
                    }
                } else if (rest[i] == '?' && chunk[chunkPosition] != rest[i]) {
                    rest[i] = chunk[chunkPosition];
                    i = 0;
                    chunkPosition = 0;
                    continue;
                } else if (chunk[chunkPosition] == '?' && chunk[chunkPosition] != rest[i]) {
                    chunk[chunkPosition] = rest[i];
                    i = 0;
                    chunkPosition = 0;
                    continue;
                } else { // our chunk char is a non ? and doesn't equal the char in rest
                    found = false;
                    break; // break out of our loop and increase our chunk size
                }
                i++;
            }
            if (found) {
                if (chunk.empty()) {
                    answer += rest.size();
                } else {
                    answer += chunk.size();
                }
                break;
            }
        }

        if (!found) {
            answer += barcode.size();
        }
    }

    return answer;
}

int Day4::part2(std::string_view input) {
    int answer = 0;

    std::vector<char> barcode = input | std::views::filter([](char c) {
                                    return c != '\n';
                                })
                                | std::ranges::to<std::vector<char>>();

    bool found = true;
    for (int chunkSize = 1; chunkSize < static_cast<int>(barcode.size()); chunkSize++) {
        auto chunk = std::vector<char>(barcode.begin(), barcode.begin() + chunkSize);
        auto rest = std::vector<char>(barcode.begin(), barcode.end());
        int chunkPosition = 0;
        found = true;

        int i = 0;
        while (i < static_cast<int>(rest.size())) {
            if (chunk[chunkPosition] == rest[i]) {
                chunkPosition++;
                if (chunkPosition >= static_cast<int>(chunk.size())) {
                    chunkPosition = 0;
                }
            } else if (rest[i] == '?' && chunk[chunkPosition] != rest[i]) {
                rest[i] = chunk[chunkPosition];
                i = 0;
                chunkPosition = 0;
                continue;
            } else if (chunk[chunkPosition] == '?' && chunk[chunkPosition] != rest[i]) {
                chunk[chunkPosition] = rest[i];
                i = 0;
                chunkPosition = 0;
                continue;
            } else { // our chunk char is a non ? and doesn't equal the char in rest
                found = false;
                break; // break out of our loop and increase our chunk size
            }
            i++;
        }
        if (found) {
            if (chunk.empty()) {
                answer += rest.size();
            } else {
                answer += chunk.size();
            }
            break;
        }
    }

    if (!found) {
        answer += barcode.size();
    }

    return answer;
}
