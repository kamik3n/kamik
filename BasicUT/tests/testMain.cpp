#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../src/Converter.h"

struct TestCase
{
    std::string name;
    std::function<int()> run;
};

class Fixture
{
public:
    void AddTest(std::string name, std::function<int()> test)
    {
        tests.push_back({std::move(name), std::move(test)});
    }

    int Run() const
    {
        int passed = 0;
        int failed = 0;
        for (const auto& test : tests)
        {
            try
            {
                if (test.run() == 0)
                {
                    ++passed;
                    std::cout << "[PASS] " << test.name << '\n';
                }
                else
                {
                    ++failed;
                    std::cout << "[FAIL] " << test.name << '\n';
                }
            }
            catch (const std::exception& error)
            {
                ++failed;
                std::cout << "[FAIL] " << test.name << ": " << error.what() << '\n';
            }
        }
        std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
        return failed == 0 ? 0 : 1;
    }

private:
    std::vector<TestCase> tests;
};

int TestNegativeInput()
{
    try
    {
        NConverter::Convert(-1, NConverter::EConversionType::MillimeterToMeter);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }
    return 1;
}

int TestUnsupportedConversion()
{
    try
    {
        NConverter::Convert(1, NConverter::EConversionType::UnsupportedConversion);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }
    return 1;
}

int TestConversion(NConverter::EConversionType type, double input, double expected)
{
    return NConverter::Convert(0, type) == 0 &&
                   NConverter::Convert(input, type) == expected
               ? 0 : 1;
}

int main()
{
    using NConverter::EConversionType;
    Fixture fixture;
    fixture.AddTest("TestNegativeInput", TestNegativeInput);
    fixture.AddTest("TestUnsupportedConversionType", TestUnsupportedConversion);
    fixture.AddTest("TestMillimeterToMeter", [] {
        return TestConversion(EConversionType::MillimeterToMeter, 1500, 1.5);
    });
    fixture.AddTest("TestCentimeterToMeter", [] {
        return TestConversion(EConversionType::CentimeterToMeter, 150, 1.5);
    });
    fixture.AddTest("TestDecimeterToMeter", [] {
        return TestConversion(EConversionType::DecimeterToMeter, 15, 1.5);
    });
    fixture.AddTest("TestMeterToKilometer", [] {
        return TestConversion(EConversionType::MeterToKilometer, 1500, 1.5);
    });
    return fixture.Run();
}
