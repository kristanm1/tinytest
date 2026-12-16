#include "tinytest/tinytest.hpp"
#include "tinytest/bundle.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

using namespace tinytest;

TinyTest* TinyTest::s_instance = nullptr;

TinyTest& TinyTest::instance()
{
    if (!s_instance)
    {
        s_instance = new TinyTest();
        std::atexit([]{ TinyTest::destroy(); });
    }

    return *s_instance;
}

TinyTest::TinyTest() {

}

void TinyTest::destroy()
{
    delete s_instance;
}

int TinyTest::execute()
{
    auto& instance = TinyTest::instance();
    int result     = EXIT_SUCCESS;
    for (auto bundle : instance.m_bundles)
    {
        bundle->run(instance.m_options);
        bundle->display();

        if (bundle->m_testDisplayed && bundle != instance.m_bundles.back())
            std::cout << '\n';

        if (!bundle->result())
            result = EXIT_FAILURE;
    }

    return result;
}

void TinyTest::setOption(Options::Bool option, bool value)
{
    switch (option)
    {
        case Options::Bool::ShowPass:
            TinyTest::instance().m_options.showPassedTest = value;
            break;
    }
}

void TinyTest::registerBundle(Bundle& bundle)
{
    m_bundles.push_back(&bundle);
}
