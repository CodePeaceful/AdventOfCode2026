#pragma once

class IButton
{
public:
    virtual int operator()(int) const = 0;
};