#include "Timer.h"

#include <iostream>
#include <utility>

namespace NBenchmark
{
CTimer::CTimer(std::string name)
    : start(std::chrono::steady_clock::now()), label(std::move(name))
{
}

CTimer::~CTimer()
{
    const auto elapsed = std::chrono::steady_clock::now() - start;
    const auto microseconds =
        std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
    std::cout << label << ": " << microseconds << " microseconds\n";
}
}
