#include "tinytest/tinytest.hpp"
#include "tinytest/bundle.hpp"

#include <iostream>
#include <cassert>
#include <algorithm>
#include <cstring>

using namespace tinytest;

TinyTest& TinyTest::instance()
{
    static TinyTest instance{};
    return instance;
}

TinyTest::TinyTest()
    : m_processFileCallback(Callbacks::getCallback(Callbacks::ProcessFile::FileName))
    , m_displayTestCallback(Callbacks::getCallback(Callbacks::DisplayTest::FailAndEmpty))
{}

int TinyTest::execute()
{
    auto& instance = TinyTest::instance();
    std::sort(instance.m_bundles.begin(), instance.m_bundles.end(),
        [](Bundle const* a, Bundle const* b){
            return std::strcmp(a->m_name, b->m_name) < 0;
        }
    );

    int result = EXIT_SUCCESS;
    for (std::size_t i = 0; i < instance.m_bundles.size(); i++)
    {
        auto bundle = instance.m_bundles[i];

        bundle->run(instance.m_displayTestCallback);
        bundle->display(i, i > 0 && instance.m_bundles[i - 1]->m_displayed, instance.m_processFileCallback);

        if (bundle->result() != Result::Passed)
            result = EXIT_FAILURE;
    }

    return result;
}

void TinyTest::registerBundle(Bundle& bundle)
{
    m_bundles.push_back(&bundle);
}
