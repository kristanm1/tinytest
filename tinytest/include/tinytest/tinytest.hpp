#ifndef TINYTEST_TINYTEST_HPP
#define TINYTEST_TINYTEST_HPP

#include "options.hpp"

#include <vector>

#define TINYTEST_EXECUTE tinytest::TinyTest::execute()

#define TINYTEST_SHOW_PASSED                                                 \
    tinytest::TinyTest::instance().m_displayTestCallback =                   \
    tinytest::Callbacks::getCallback(tinytest::Callbacks::DisplayTest::All)

#define TINYTEST_SHOW_ABSOLUTE_PATH                                              \
    tinytest::TinyTest::instance().m_processFileCallback =                       \
    tinytest::Callbacks::getCallback(tinytest::Callbacks::ProcessFile::FullPath)

namespace tinytest
{

    struct Bundle;

    struct TinyTest
    {
        std::vector<Bundle*> m_bundles{};

        Callbacks::processFile_t m_processFileCallback;
        Callbacks::displayTest_t m_displayTestCallback;

        static TinyTest& instance();
        static int       execute();

        TinyTest(TinyTest const&)            = delete;
        TinyTest& operator=(TinyTest const&) = delete;

        void registerBundle(Bundle& bundle);
    
    private:
        TinyTest();
    };

}

#endif
