#include "../helpers.hpp"
#include <set>

int requiredInstructions(std::string& code) {
    std::set<char> distincts;
    for (char c : code) {
        if (c != '?') {
            distincts.insert(c);
        }
    }
    if (distincts.size() < 2) {
        return 1;
    }
    for (int i = distincts.size();; ++i) {
        bool isOK = true;
        for (int j = 0; j < code.size(); ++j) {
            if (!isOK) {
                break;
            }
            if (code[j] == '?') {
                continue;
            }
            for (int k = j + i; k < code.size(); k += i) {
                if (code[k] != '?' && code[k] != code[j]) {
                    isOK = false;
                    break;
                }
            }
        }
        if (isOK) {
            return i;
        }
    }
}

int main() {
    auto codes = getFile();
    int totalInstructions = 0;
    for (auto& code : codes) {
        totalInstructions += requiredInstructions(code);
    }
    std::println("task 1: {}", totalInstructions);

    auto theCode = std::accumulate(codes.begin(), codes.end(), std::string{ });
    std::println("task 2: {}", requiredInstructions(theCode));
}