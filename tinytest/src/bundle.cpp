#include "tinytest/bundle.hpp"
#include "tinytest/tinytest.hpp"

#include <iostream>

using namespace tinytest;

namespace
{

    char const* s_outcomeLabel[] = { "[----] ", "[PASS] ", "[FAIL] "};

}

char const* Labels::result(Result result)
{
    return s_outcomeLabel[static_cast<int>(result)];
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

bool TestCase::isBundleDisplayed() const
{
    return m_bundle.m_displayed;
}

bool TestCase::isPass() const
{
    return m_result == Result::Passed;
}

void TestCase::display() const
{
    m_bundle.m_displayed = true;
    std::cout << Labels::result(m_result) << m_name << "\n";
}

Bundle::Bundle(char const* name) : m_name(name)
{
    TinyTest::instance().registerBundle(*this);
}

void Bundle::run(display_t callback)
{
    for (auto test : m_tests)
    {
        try
        {
            test->run();
        }
        catch (...)
        {
            test->setResult(Result::Failed);
        }

        switch (test->m_result)
        {
            case Result::Passed:
                m_passedCount++;
                break;
            case Result::Empty:
                m_emptyCount++;
                break;
            case Result::Failed:
            default:
                break;
        }
            
        
        callback(test);
    }
}

void Bundle::display() const
{
    std::cout << Labels::result(result()) << m_name << " [BUNDLE]" << '\n';
}

Result Bundle::result() const
{
    return m_tests.size() == m_passedCount + m_emptyCount ? Result::Passed : Result::Failed;
}

void Bundle::run()
{
    Options const& options = TinyTest::instance().getOptions();

    if (!options.showPassedTest)
        run(
            [](TestCase const* test){
                if (test->isPass())
                    return;
                
                if (!test->isBundleDisplayed() && !test->isFirstBundle())
                    std::cout << '\n';

                test->display();
            }
        );
    else
        run(
            [](TestCase const* test){
                if (!test->isBundleDisplayed() && !test->isFirstBundle())
                    std::cout << '\n';
                
                test->display();
            }
        );
}
