#pragma once

#include "IButton.hpp"

class ButtonAppend : public IButton
{
private:
    int value;
public:
    explicit ButtonAppend(int A) : value{A} {};
    int operator()(int display) const override {
        return display * 10 + value;
    }
};
