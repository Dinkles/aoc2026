#include "day6.hpp"

#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <unordered_map>
#include <vector>

std::string_view sample = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)";

class Graph {
public:
    void addEdge(int u, int v) {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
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

private:
    std::unordered_map<int, std::vector<int>> adjList;
};

int Day6::part1(std::string_view input) {
    // strip trailing newline
    input.remove_suffix(input.size() - input.find_last_not_of("\r\n") - 1);

    // our initial ids
    std::vector<int> ids = input | std::views::split('\n') | std::views::transform([](auto range) {
                               std::string_view sv(range);
                               return std::stoi(std::string(sv.substr(0, sv.find('-'))));
                           })
                           | std::ranges::to<std::vector<int>>();

    // connections for each id
    std::vector<std::vector<int>> connections
        = input | std::views::split('\n') | std::views::transform([](auto range) {
              std::string_view sv(range);
              return sv.substr(sv.find('-') + 1) | std::views::split(',')
                     | std::views::transform([](auto token) {
                           std::string_view sv(token);
                           return std::stoi(std::string(sv));
                       });
          })
          | std::ranges::to<std::vector<std::vector<int>>>();

    Graph lights;

    for (int i = 0; i < static_cast<int>(ids.size()); i++) {
        for (const auto& connection : connections[i]) {
            lights.addEdge(ids[i], connection);
        }
    }

    std::map<float, int> averages;
    for (auto id : ids) {
        float average = lights.averageDistance(id);
        averages.emplace(average, id);
    }

    return averages.begin()->second;
}

int Day6::part2(std::string_view input) {
    int answer = 0;

    return answer;
}
