#pragma once

#include <string_view>

class IDay {
public:
    virtual int part1(std::string_view) = 0;
    virtual int part2(std::string_view) = 0;
    virtual ~IDay() = default;
};
