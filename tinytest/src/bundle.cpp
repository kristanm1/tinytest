#include "tinytest/bundle.hpp"
#include "tinytest/tinytest.hpp"

#include <iostream>

using namespace tinytest;

char const* Labels::result(bool result)
{
    return result ? "[PASS] " : "[FAIL] ";
}

TestCase::TestCase(Bundle& bundle, char const* name, function_t function)
    : m_bundle(bundle)
    , m_name(name)
    , m_function(function)
{
    bundle.m_tests.push_back(this);
}

bool TestCase::isFirstBundle() const
{
    return TinyTest::instance().m_bundles[0] == &m_bundle;
}

bool TestCase::isBundleSeparated() const
{
    return m_bundle.m_separated;
}

void TestCase::separate() const
{
    m_bundle.m_separated = true;
}

void TestCase::display(bool result) const
{
    std::cout << Labels::result(result) << m_name << "\n";
}

Bundle::Bundle(char const* name) : m_name(name)
{
    TinyTest::instance().registerBundle(*this);
}

void Bundle::run(display_t callback)
{
    for (auto test : m_tests)
    {
        bool result = test->run();
        if (result)
            m_passedCount++;
        
        m_separated |= callback(test, result);
    }
}

void Bundle::display() const
{
    std::cout << Labels::result(result()) << m_name << " [BUNDLE]" << '\n';
}

void Bundle::run(Options const& options)
{
    if (!options.showPassedTest)
        run(
            [](TestCase const* test, bool result){
                if (!result)
                {
                    if (!test->isBundleSeparated() && !test->isFirstBundle())
                    {
                        test->separate();
                        std::cout << '\n';
                    }

                    test->display(result);
                }
                
                return !result;
            }
        );
    else
        run(
            [](TestCase const* test, bool result){
                test->display(result);
                return true;
            }
        );
}
