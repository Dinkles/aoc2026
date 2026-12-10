#include "day6.hpp"

#include <cmath>
#include <map>
#include <numbers>
#include <numeric>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

class Graph {
public:
    void addEdge(int u, int v) {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    std::map<int, int> getDistances(int start) {
        std::unordered_map<int, bool> visited;
        std::map<int, int> distances;

        std::queue<int> queue;
        visited[start] = true;
        distances[start] = 0;
        queue.push(start);

        while (!queue.empty()) {
            int current = queue.front();
            queue.pop();

            for (int x : adjList[current]) {
                if (!visited[x]) {
                    visited[x] = true;
                    distances[x] = distances[current] + 1;
                    queue.push(x);
                }
            }
        }

        return distances;
    }

    float averageDistance(int start) {
        std::unordered_map<int, bool> visited;
        std::unordered_map<int, int> distances;

        std::queue<int> queue;
        visited[start] = true;
        distances[start] = 0;
        queue.push(start);

        while (!queue.empty()) {
            int current = queue.front();
            queue.pop();

            for (int x : adjList[current]) {
                if (!visited[x]) {
                    visited[x] = true;
                    distances[x] = distances[current] + 1;
                    queue.push(x);
                }
            }
        }

        auto vals = distances | std::views::values;
        float average = std::reduce(vals.begin(), vals.end());
        return average / distances.size();
    }

    std::vector<int> getCorners() {
        std::vector<int> corners;

        for (const auto& x : adjList) {
            if (x.second.size() == 2) {
                corners.push_back(x.first);
            }
        }

        return corners;
    }

private:
    std::unordered_map<int, std::vector<int>> adjList;
};

int Day6::part1(std::string_view input) {
    auto connectionsMap =
        input
        | std::views::split('\n')
        | std::views::transform([](auto line) {
              std::string_view sv(line);
              auto pos = sv.find('-');

              return std::pair{std::stoi(std::string(sv.substr(0, pos))),
                               sv.substr(pos + 1)
                                   | std::views::split(',')
                                   | std::views::transform([](auto token) {
                                         return std::stoi(std::string(std::string_view(token)));
                                     })
                                   | std::ranges::to<std::vector<int>>()};
          })
        | std::ranges::to<std::unordered_map<int, std::vector<int>>>();

    Graph lights;
    for (const auto& [id, connections] : connectionsMap) {
        for (const auto& connection : connections) {
            lights.addEdge(id, connection);
        }
    }

    std::vector<int> corners = lights.getCorners();
    std::vector<std::map<int, int>> cornerDistances;
    for (const auto& corner : corners) {
        cornerDistances.push_back(lights.getDistances(corner));
    }

    std::map<std::pair<int, int>, int> distanceMap;
    for (const auto& cornerDistanceMap : cornerDistances) {
        for (const auto& x : cornerDistanceMap) {
            distanceMap[x] += 1;
        }
    }

    int middleId;
    for (const auto [pair, num] : distanceMap) {
        if (num == 4) { // only the middle point should have the same distance from each corner
            middleId = pair.first;
        }
    }

    return middleId;
}

void translate(std::map<int, std::pair<int, int>>& graphMap, int x, int y) {
    for (auto& [id, coords] : graphMap) {
        coords.first += x;
        coords.second += y;
    }
}

void reflect(std::map<int, std::pair<int, int>>& graphMap, int x, int y) {
    for (auto& [id, coords] : graphMap) {
        coords.first *= x;
        coords.second *= y;
    }
}

void rotateAroundPoint(std::map<int, std::pair<int, int>>& graphMap, int pointId, int amount) {
    double rad = amount * (std::numbers::pi / 180.0);
    double cosA = std::cos(rad);
    double sinA = std::sin(rad);

    auto [pointX, pointY] = graphMap.at(pointId);
    for (auto& [id, map] : graphMap) {
        double x = static_cast<double>(map.first - pointX);
        double y = static_cast<double>(map.second - pointY);

        map.first = std::round(x * cosA - y * sinA + pointX);
        map.second = std::round(x * sinA + y * cosA + pointY);
    }
}

int Day6::part2(std::string_view input) {
    auto connectionsMap =
        input
        | std::views::split('\n')
        | std::views::transform([](auto line) {
              std::string_view sv(line);
              auto pos = sv.find('-');

              return std::pair{std::stoi(std::string(sv.substr(0, pos))),
                               sv.substr(pos + 1)
                                   | std::views::split(',')
                                   | std::views::transform([](auto token) {
                                         return std::stoi(std::string(std::string_view(token)));
                                     })
                                   | std::ranges::to<std::vector<int>>()};
          })
        | std::ranges::to<std::unordered_map<int, std::vector<int>>>();

    std::map<int, std::pair<int, int>> correctCoords = {
        {1, std::pair{47, 30}}, {2, std::pair{29, 59}}, {3, std::pair{56, 35}}};

    Graph lights;
    for (const auto& [id, connections] : connectionsMap) {
        for (const auto& connection : connections) {
            lights.addEdge(id, connection);
        }
    }

    std::vector<int> corners = lights.getCorners();
    std::vector<std::map<int, int>> cornerDistances;
    for (const auto& corner : corners) {
        cornerDistances.push_back(lights.getDistances(corner));
    }

    std::map<std::pair<int, int>, int> distanceMap;
    for (const auto& cornerDistanceMap : cornerDistances) {
        for (const auto& x : cornerDistanceMap) {
            distanceMap[x] += 1;
        }
    }

    int middleId;
    for (const auto [pair, num] : distanceMap) {
        if (num == 4) { // only the middle point should have the same distance from each corner
            middleId = pair.first;
        }
    }

    std::map<int, std::pair<int, int>> distances;
    for (const auto& [id, distance] : cornerDistances[0]) {
        distances[id].first = distance;
    }
    for (const auto& [id, distance] : cornerDistances[3]) {
        distances[id].second = distance;
    }

    std::map<int, std::pair<int, int>> coords;
    int cornerDistance = distances[corners[0]].second;
    for (const auto& [id, distancePair] : distances) {
        coords[id].first = (distancePair.first - distancePair.second + cornerDistance) / 2;
        coords[id].second = (distancePair.first + distancePair.second - cornerDistance) / 2;
    }

    std::vector<std::pair<int, int>> reflections = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
    bool found = false;
    auto origCoords = coords;

    for (const auto& [xRef, yRef] : reflections) {
        if (found) {
            break;
        }

        coords = origCoords;

        for (int i = 0; i < 4; i++) {
            reflect(coords, xRef, yRef);
            rotateAroundPoint(coords, middleId, 90 * i);

            int xDiff = correctCoords[1].first - coords[1].first;
            int yDiff = correctCoords[1].second - coords[1].second;
            translate(coords, xDiff, yDiff);

            if (correctCoords[1] == coords[1] && correctCoords[2] == coords[2]
                && correctCoords[3] == coords[3]) {
                found = true;
                break;
            }
        }
    }

    int answer = coords[2026].first;
    answer *= 100;
    answer += coords[2026].second;

    std::println("Day 6 part 2 is weird in that it is not just a single number but instead coords "
                 "so the answer is the first 2 digits, last 2 digits");
    return answer;
}
