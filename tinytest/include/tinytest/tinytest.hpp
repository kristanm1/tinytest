#ifndef TT_TINYTEST_HPP
#define TT_TINYTEST_HPP

#include "options.hpp"

#include <vector>

#define TINYTEST_EXECUTE tinytest::TinyTest::execute()

#define TINYTEST_SHOW_PASSED \
    tinytest::TinyTest::instance().setOption(tinytest::Options::Bool::ShowPass, true);

namespace tinytest
{

    class Bundle;

    class TinyTest
    {
    public:
        static TinyTest& instance();
        static int       execute();
    
    private:
        static void destroy();

        static TinyTest* s_instance;

    public:
        TinyTest(TinyTest const&)            = delete;
        TinyTest& operator=(TinyTest const&) = delete;

        void registerBundle(Bundle const& bundle);

        void setOption(Options::Bool option, bool value);

    private:
        TinyTest();

        std::vector<Bundle const*> m_bundles{};
        Options                    m_options{};
    };

}

#endif
