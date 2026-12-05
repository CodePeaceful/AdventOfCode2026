#pragma once

#include "IButton.hpp"

class ButtonMultiply : public IButton
{
private:
    int factor;
public:
    explicit ButtonMultiply(int A) : factor{A} {};
    int operator()(int display) const override {
        return display * factor;
    }
};
