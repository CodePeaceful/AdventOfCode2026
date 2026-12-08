#include "../helpers.hpp"

int main() {
    auto data = getFile();
    std::string text = data[0].substr(6);
    int pS = std::stoi(data[1].substr(16));
    int pL = std::stoi(data[2].substr(17));

    for (int i = 0; text.size() < pS + pL; ++i) {
        auto addon = text.substr(i, i + 1);
        std::reverse(addon.begin(), addon.end());
        text.append(addon);
    }
    std::println("task 1: {}", text.substr(pS - 1, pL));

    std::size_t steps = 0;
    text = data[0].substr(6);
    std::size_t size = text.size();

    while (100000000000000ull + pS + pL > size) {
        ++steps;
        size += steps;
    }
    size -= steps;
    std::size_t neededSize = steps * 2ull - 1ull;
    for (int i = 0; text.size() < neededSize; ++i) {
        auto addon = text.substr(i, i + 1);
        std::reverse(addon.begin(), addon.end());
        text.append(addon);
    }
    auto shiftedStart = 100000000000000ull + pS - size;
    auto addon = text.substr(steps - 1, steps);
    std::reverse(addon.begin(), addon.end());

    std::println("task 2: {}", addon.substr(shiftedStart - 1, pL));
}