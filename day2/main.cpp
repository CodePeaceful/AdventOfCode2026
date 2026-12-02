#include "../helpers.hpp"

int main() {
    std::array colorOrder{'r', 'o', 'y', 'g', 'b', 'v'};
    auto transformer = [&colorOrder](char oldPos, char newPos) {
        int index = 0;
        while (true) {
            if (colorOrder[index] == oldPos) {
                break;
            }
            ++index;
        }
        int value = 1;
        for (int endIndex = (index + 1) % colorOrder.size(); colorOrder[endIndex] != newPos; ) {
            ++value;
            ++endIndex;
            endIndex %= colorOrder.size();
        }
        return value;
        };
    auto data = "r" + getFile()[0];
    auto steps = std::views::pairwise_transform(data, transformer);
    int val = std::reduce(steps.begin(), steps.end());
    std::println("task 1: {}", val);

    int val2 = getFile()[0].size() * 6 - 5;// assuming all colers exist
    std::println("task 2: {}", val2);
}