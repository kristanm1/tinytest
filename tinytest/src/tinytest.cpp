#include "tinytest/tinytest.hpp"
#include "tinytest/bundle.hpp"

#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <cstring>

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
    int result = EXIT_SUCCESS;
    for (int i = 0; i < instance.m_bundles.size(); i++)
    {
        auto bundle = instance.m_bundles[i];
        bundle->run();

        if (!bundle->m_displayed && i > 0 && instance.m_bundles[i - 1]->m_displayed)
            std::cout << '\n';
        
        bundle->display();

        if (bundle->result() != Result::Passed)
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
