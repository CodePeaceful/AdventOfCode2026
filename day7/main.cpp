#include "../helpers.hpp"
#include <map>
#include <queue>

void findPosition(std::map<std::string, std::pair<int, int>>& foundPositions, const std::map<std::string, std::string>& info, std::string word) {
    if (info.at(word)[0] == 'a') {
        auto pos = info.at(word).substr(3) | std::views::split(',') | std::ranges::to<std::vector<std::string>>();
        foundPositions[word] = std::make_pair(std::stoi(pos[0]), std::stoi(pos[1]));
        return;
    }
    if (info.at(word)[0] == 'b') {
        auto partners = info.at(word).substr(8) | std::views::split(std::string{" and "}) | std::ranges::to<std::vector<std::string>>();
        if (!foundPositions.contains(partners[0])) {
            findPosition(foundPositions, info, partners[0]);
        }
        if (!foundPositions.contains(partners[1])) {
            findPosition(foundPositions, info, partners[1]);
        }
        auto p0 = foundPositions[partners[0]];
        auto p1 = foundPositions[partners[1]];
        foundPositions[word] = std::make_pair((p0.first + p1.first) / 2, (p0.second + p1.second) / 2);
        return;
    }
    auto awayFrom = info.at(word) | std::views::split(std::string{" from "}) | std::ranges::to<std::vector<std::string>>();
    if (!foundPositions.contains(awayFrom[1])) {
        findPosition(foundPositions, info, awayFrom[1]);
    }
    auto pos = awayFrom[0] | std::views::split(',') | std::ranges::to<std::vector<std::string>>();
    auto from = foundPositions[awayFrom[1]];
    foundPositions[word] = std::make_pair(from.first + std::stoi(pos[0]), from.second + std::stoi(pos[1]));
}

int main() {
    auto data = getFile();
    std::map<std::string, std::string> info;

    for (const auto& line : data) {
        auto splited = std::views::split(line, std::string{" is "}) | std::ranges::to<std::vector<std::string>>();
        info[splited[0]] = splited[1];
    }
    std::map<std::string, std::pair<int, int>> foundPositions;
    findPosition(foundPositions, info, "SHOVEL");
    std::println("task 1: {}", foundPositions["SHOVEL"]);


    // task 2 does not work requires special tricks

    std::queue<std::pair<std::string, std::string>> realInfo;
    for (const auto& line : data) {
        auto splited = std::views::split(line, std::string{" is "}) | std::ranges::to<std::vector<std::string>>();
        realInfo.push(std::make_pair(splited[0], splited[1]));
    }
    foundPositions.clear();
    while (!realInfo.empty()) {
        auto workInfo = realInfo.front();
        realInfo.pop();
        if (workInfo.second[0] == 'a') {
            auto pos = workInfo.second.substr(3) | std::views::split(',') | std::ranges::to<std::vector<std::string>>();
            foundPositions[workInfo.first] = std::make_pair(std::stoi(pos[0]), std::stoi(pos[1]));
            continue;
        }
        if (workInfo.second[0] == 'b') {
            auto a = workInfo.first;
            auto partners = workInfo.second.substr(8) | std::views::split(std::string{" and "}) | std::ranges::to<std::vector<std::string>>();
            int found = 0;
            if (foundPositions.contains(a)) {
                ++found;
            }
            if (foundPositions.contains(partners[0])) {
                ++found;
            }
            if (foundPositions.contains(partners[1])) {
                ++found;
            }
            if (found < 2) {
                realInfo.push(workInfo);
                continue;
            }
            if (found == 3) {
                continue;
            }
            if (foundPositions.contains(partners[0]) && foundPositions.contains(partners[1])) {
                auto p0 = foundPositions[partners[0]];
                auto p1 = foundPositions[partners[1]];
                foundPositions[a] = std::make_pair((p0.first + p1.first) / 2, (p0.second + p1.second) / 2);
                continue;
            }
            if (foundPositions.contains(partners[0])) {
                auto p0 = foundPositions[partners[0]];
                auto ps = foundPositions[a];
                foundPositions[partners[1]] = std::make_pair(ps.first * 2 - p0.first, ps.second * 2 - p0.second);
                continue;
            }
            auto p1 = foundPositions[partners[1]];
            auto ps = foundPositions[a];
            foundPositions[partners[0]] = std::make_pair(ps.first * 2 - p1.first, ps.second * 2 - p1.second);
            continue;
        }
        auto awayFrom = workInfo.second | std::views::split(std::string{" from "}) | std::ranges::to<std::vector<std::string>>();
        if (foundPositions.contains(workInfo.first) && foundPositions.contains(awayFrom[1])) {
            continue;
        }
        if (foundPositions.contains(workInfo.first)) {
            auto pos = awayFrom[0] | std::views::split(',') | std::ranges::to<std::vector<std::string>>();
            auto to = foundPositions[workInfo.first];
            foundPositions[awayFrom[1]] = std::make_pair(to.first - std::stoi(pos[0]), to.second - std::stoi(pos[1]));
            continue;
        }
        if (foundPositions.contains(awayFrom[1])) {
            auto pos = awayFrom[0] | std::views::split(',') | std::ranges::to<std::vector<std::string>>();
            auto from = foundPositions[awayFrom[1]];
            foundPositions[workInfo.first] = std::make_pair(from.first + std::stoi(pos[0]), from.second + std::stoi(pos[1]));
            continue;
        }
        realInfo.push(workInfo);
    }
    std::println("task 2: {}", foundPositions["X"]);

}