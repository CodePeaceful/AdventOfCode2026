#include "../helpers.hpp"
#include <flat_map>
#include <flat_set>

int main() {
    std::flat_map<int, std::flat_set<int>> connections;
    auto data = getFile();
    for (const auto& line : data) {
        auto v = split(line, '-');
        int start = std::stoi(v[0]);
        auto partners = split(v[1], ',') | std::views::transform([](auto& s) {return std::stoi(s); });
        for (int p : partners) {
            connections[start].insert(p);
            connections[p].insert(start);
        }
    }
    auto start = *std::find_if(connections.begin(), connections.end(), [](auto p) {return p.second.size() == 2; });
    std::flat_set<int> placed;
    std::vector<std::vector<int>> grid;
    // Top line
    grid.emplace_back();
    grid[0].push_back(start.first);
    placed.insert(start.first);
    int newNum = *start.second.begin();
    auto neighbors = connections[newNum];
    grid.back().push_back(newNum);
    placed.insert(newNum);
    while (neighbors.size() == 3) {
        for (int i : neighbors) {
            if (!placed.contains(i) && connections[i].size() < 4) {
                newNum = i;
                break;
            }
        }
        neighbors = connections[newNum];
        grid.back().push_back(newNum);
        placed.insert(newNum);
    }
    // main field
    neighbors = connections[grid.back().front()];
    bool first = true;
    while (neighbors.size() == 3 || first) {
        first = false;
        grid.emplace_back();
        for (int i : neighbors) {
            if (!placed.contains(i)) {
                newNum = i;
                break;
            }
        }
        neighbors = connections[newNum];
        grid.back().push_back(newNum);
        placed.insert(newNum);
        bool innerFirst = true;
        while (neighbors.size() == 4 || innerFirst) {
            innerFirst = false;
            for (int i : neighbors) {
                if (!placed.contains(i) && connections[i].contains((*(grid.end() - 2))[grid.back().size()])) {
                    newNum = i;
                    break;
                }
            }
            neighbors = connections[newNum];
            grid.back().push_back(newNum);
            placed.insert(newNum);
        }
        neighbors = connections[grid.back().front()];
    }

    // bottom line
    neighbors = connections[grid.back().back()];
    while (neighbors.size() == 3) {
        for (int i : neighbors) {
            if (!placed.contains(i)) {
                newNum = i;
                break;
            }
        }
        neighbors = connections[newNum];
        grid.back().push_back(newNum);
        placed.insert(newNum);
    }

    std::println("task 1: {}", grid[grid.size() / 2][grid.front().size() / 2]);

    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[i].size(); ++j) {
            if (grid[i][j] == 1) {
                std::println("1 at: {}, {}", i, j);
            }if (grid[i][j] == 2) {
                std::println("2 at: {}, {}", i, j);
            }if (grid[i][j] == 3) {
                std::println("3 at: {}, {}", i, j);
            }if (grid[i][j] == 2026) {
                std::println("2026 at: {}, {}", i, j);
            }
        }
    }
    // math by hand
}