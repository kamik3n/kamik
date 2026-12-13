#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace NBenchmark
{
template <class T>
void BubbleSortClassic(std::vector<T>& values)
{
    if (values.size() < 2)
        return;

    for (std::size_t pass = 0; pass < values.size() - 1; ++pass)
    {
        for (std::size_t index = 0; index < values.size() - 1; ++index)
        {
            if (values[index] > values[index + 1])
                std::swap(values[index], values[index + 1]);
        }
    }
}

template <class T>
void StdSort(std::vector<T>& values)
{
    std::sort(values.begin(), values.end());
}
}
