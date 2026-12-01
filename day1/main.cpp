#include "../helpers.hpp"
#include <map>

int main() {
    auto lines = getFile();
    std::map<int, int> counters;
    for (auto i : lines | std::views::transform([](auto& s) {return stoi(s); })) {
        counters[i]++;
    }
    auto view = counters | std::ranges::to<std::vector<std::pair<int, int>>>();
    std::ranges::sort(view, std::greater<int>(), &std::pair<int, int>::second);
    int result = view[0].first * view[1].first * view[2].first;
    std::println("task 1: {}", result);

    std::ranges::sort(view, std::less<int>(), &std::pair<int, int>::second);
    result = view[0].first * view[1].first * view[2].first;
    std::println("task 2: {}", result);
}