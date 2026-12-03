#include "../helpers.hpp"

int main() {
    auto forrest = getFile();
    forrest = forrest | std::views::filter([](auto& s) {return !s.empty(); }) | std::ranges::to<std::vector>();
    int squares = 0;
    int nonGridAligned = 0;
    for (int i = 0; i < forrest.size(); ++i) {
        for (int j = 0; j < forrest[0].size(); ++j) {
            if (forrest[i][j] == '#') {
                for (int steps = 1; steps + j < forrest[0].size() && steps + i < forrest.size(); ++steps) {
                    if (forrest[i + steps][j] == '#' && forrest[i][j + steps] == '#' && forrest[i + steps][j + steps] == '#') {
                        ++squares;
                    }
                }
                for (int steps = 1; steps < forrest.size(); ++steps) {
                    for (int rotation = 1; j >= rotation && j + steps < forrest[0].size() && i + rotation + steps < forrest.size(); ++rotation) {
                        if (forrest[i + rotation][j + steps] == '#' && forrest[i + steps + rotation][j + steps - rotation] == '#' && forrest[i + steps][j - rotation] == '#') {
                            ++nonGridAligned;
                        }
                    }
                }
            }
        }
    }
    std::println("task 1: {}", squares);
    std::println("task 2: {}", squares + nonGridAligned);
}