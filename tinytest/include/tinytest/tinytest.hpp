#ifndef TINYTEST_TINYTEST_HPP
#define TINYTEST_TINYTEST_HPP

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
        friend class TestCase;
        friend class Bundle;
    public:
        static TinyTest& instance();
        static int       execute();
    
    private:
        static void destroy();

        static TinyTest* s_instance;

    public:
        TinyTest(TinyTest const&)            = delete;
        TinyTest& operator=(TinyTest const&) = delete;

        void registerBundle(Bundle& bundle);

        void setOption(Options::Bool option, bool value);
        Options const& getOptions() const { return m_options; };

    private:
        TinyTest();

        Options              m_options{};
        std::vector<Bundle*> m_bundles{};
    };

}

#endif
