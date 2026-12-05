#pragma once

#include "IButton.hpp"

class ButtonDivide : public IButton
{
private:
    int factor;
public:
    explicit ButtonDivide(int A) : factor{A} {};
    int operator()(int display) const override {
        return display / factor;
    }
};
