#pragma once
#include <sstream>

#include "IButton.hpp"

class ButtonOctal : public IButton
{
public:
    int operator()(int display) const override {
        std::stringstream octal;
        octal << std::oct << display;
        return std::stoi(octal.str());
    }
};