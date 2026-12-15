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

void TinyTest::destroy()
{
    delete s_instance;
}

int TinyTest::execute()
{
    int result = EXIT_SUCCESS;
    for (auto bundle : TinyTest::instance().m_bundles)
    {
        bool bundleResult = bundle->execute();
        std::cout << Bundle::resultLabel(bundleResult) << bundle->m_name << " [BUNDLE]\n" << std::endl;

        if (!bundleResult)
            result = EXIT_FAILURE;
    }

    return result;
}

void TinyTest::registerBundle(Bundle const& bundle)
{
    m_bundles.push_back(&bundle);
}
