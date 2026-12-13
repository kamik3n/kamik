#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "../src/Sorting.h"
#include "../src/Timer.h"

std::vector<int> MakeInts(std::size_t size)
{
    std::mt19937 generator(20261119);
    std::uniform_int_distribution<int> distribution(0, 1000);
    std::vector<int> values(size);
    for (auto& value : values)
        value = distribution(generator);
    return values;
}

std::vector<double> MakeDoubles(std::size_t size)
{
    std::mt19937 generator(1);
    std::uniform_real_distribution<double> distribution(0, 1000);
    std::vector<double> values(size);
    for (auto& value : values)
        value = distribution(generator);
    return values;
}

std::vector<std::string> MakeStrings(std::size_t size)
{
    std::vector<std::string> values(size);
    for (std::size_t index = 0; index < size; ++index)
        values[index] = std::string(index % 8 + 1, 'a') + std::to_string(index);
    return values;
}

template <class T>
int Check(const std::string& label, std::vector<T> values)
{
    auto standardValues = values;
    {
        NBenchmark::CTimer timer(label + " BubbleSortClassic");
        NBenchmark::BubbleSortClassic(values);
    }
    {
        NBenchmark::CTimer timer(label + " std::sort");
        NBenchmark::StdSort(standardValues);
    }

    const bool valid = std::is_sorted(values.begin(), values.end()) &&
                       std::is_sorted(standardValues.begin(), standardValues.end()) &&
                       values == standardValues;
    if (!valid)
        std::cerr << "[FAIL] " << label << ": results differ\n";
    return valid ? 0 : 1;
}

int main()
{
    for (std::size_t size : {0u, 1u, 2u, 1000u, 5000u})
    {
        if (Check("int", MakeInts(size)) ||
            Check("double", MakeDoubles(size)) ||
            Check("string", MakeStrings(size)))
            return 1;
    }
    return 0;
}
