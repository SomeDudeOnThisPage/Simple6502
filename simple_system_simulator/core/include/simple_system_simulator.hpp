#pragma once

#include <cstdint>
#include <format>
#include <iostream>
// #include <spdlog/spdlog.h>

namespace simpsys {

template<typename T>
concept TUnsignedIntegralType = std::unsigned_integral<T>; // technically also char but cmon

// namespace Logger = spdlog;

#define DEBUG(fmt, ...) \
    std::cout << std::format(fmt, __VA_ARGS__) << std::endl;

}
