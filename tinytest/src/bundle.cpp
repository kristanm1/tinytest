#include "tinytest/bundle.hpp"
#include "tinytest/tinytest.hpp"

#include <iostream>

using namespace tinytest;

namespace
{
    char const* sc_pass = "[PASS] ";
    char const* sc_fail = "[FAIL] ";
}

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
    return result ? sc_pass : sc_fail;
}

bool Bundle::execute(showFunc_t func) const
{
    bool result = true;
    for (auto test : m_tests)
        if (!func(test))
            result = false;

    return result;
}

bool Bundle::execute(Options const& options) const
{
    if (!options.showPassedTest)
        return execute(
            [](TestCase const* test){
                bool testResult = test->m_function();
                if (!testResult)
                    std::cout << sc_fail << test->m_name << "\n";
                return testResult;
            }
        );

    return execute(
        [](TestCase const* test){
            bool testResult = test->m_function();
            std::cout << Bundle::resultLabel(testResult) << test->m_name << "\n";
            return testResult;
        }
    );
}
