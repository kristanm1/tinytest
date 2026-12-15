#include "tinytest/bundle.hpp"
#include "tinytest/tinytest.hpp"

#include <iostream>

using namespace tinytest;

TestCase::TestCase(Bundle& bundle, char const* name, Function function)
    : m_name(name)
    , m_function(function)
{
    bundle.m_tests.push_back(this);
}

Bundle::Bundle(char const* name) : m_name(name)
{
    TinyTest::instance().registerBundle(*this);
}

char const* Bundle::resultLabel(bool result)
{
    return result ? "[PASS] " : "[FAIL] ";
}

bool Bundle::execute() const
{
    bool result = true;
    for (auto test : m_tests)
    {
        bool testResult = test->m_function();
        std::cout << Bundle::resultLabel(testResult) << test->m_name << "\n";

        if (!testResult)
            result = testResult;
    }

    return result;
}
