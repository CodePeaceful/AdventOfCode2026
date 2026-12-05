#pragma once
#include <string>
#include <algorithm>

#include "IButton.hpp"

class ButtonReplace : public IButton
{
private:
    char oldValue;
    char newValue;
public:
    ButtonReplace(char A, char B) : oldValue{A}, newValue{B} {}
    int operator()(int display) const override {
        auto val = std::to_string(display);
        std::replace(val.begin(), val.end(), oldValue, newValue);
        return std::stoi(val);
    }
};
