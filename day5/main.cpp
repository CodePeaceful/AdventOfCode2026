#include "../helpers.hpp"
#include "ButtonAppend.hpp"
#include "ButtonDivide.hpp"
#include "ButtonMultiply.hpp"
#include "ButtonOctal.hpp"
#include "ButtonReplace.hpp"
#include <memory>
#include <set>

void fancyPress(std::set<int>& fancyResults, const std::vector<std::unique_ptr<IButton>>& buttons, int value) {
    for (const auto& press : buttons) {
        int val = (*press)(value);
        if (val < 10'000) {
            if (fancyResults.insert(val).second) {
                fancyPress(fancyResults, buttons, val);
            }
        }
    }
}

int main() {
    auto data = getFile()[0] | std::views::filter([](char c) {return c != '[' && c != ']'; }) | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
    std::vector<std::unique_ptr<IButton>> buttons;
    for (auto buttonDescription : data) {
        if (buttonDescription[0] == '*') {
            buttons.push_back(std::make_unique<ButtonMultiply>(std::stoi(buttonDescription.substr(1))));
            continue;
        }
        if (buttonDescription[0] == '/') {
            buttons.push_back(std::make_unique<ButtonDivide>(std::stoi(buttonDescription.substr(1))));
            continue;
        }
        if (buttonDescription[0] == 'o') {
            buttons.push_back(std::make_unique<ButtonOctal>());
            continue;
        }
        if (buttonDescription[0] == 'b') {
            buttons.push_back(std::make_unique<ButtonDivide>(10));
            continue;
        }
        if (std::ranges::all_of(buttonDescription, [](char c) {return std::isdigit(c); })) {
            buttons.push_back(std::make_unique<ButtonAppend>(std::stoi(buttonDescription)));
            continue;
        }
        auto AB = buttonDescription | std::views::split(std::string{"->"}) | std::ranges::to<std::vector<std::string>>();
        buttons.push_back(std::make_unique<ButtonReplace>(AB[0][0], AB[1][0]));
    }
    std::set<int> results;
    results.insert(0);
    for (const auto& press : buttons) {
        int val = 0;
        val = (*press)(val);
        results.insert(val);
        for (const auto& press : buttons) {
            int val2 = val;
            val2 = (*press)(val2);
            results.insert(val2);
            for (const auto& press : buttons) {
                int val3 = val2;
                val3 = (*press)(val3);
                results.insert(val3);
            }
        }
    }
    std::println("task 1: {}", std::reduce(results.begin(), results.end()));
    std::set<int> fancyResults;
    results.insert(0);
    fancyPress(fancyResults, buttons, 0);
    std::println("task 2: {}", std::reduce(fancyResults.begin(), fancyResults.end()));
}