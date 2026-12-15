#ifndef TT_TINYTEST_HPP
#define TT_TINYTEST_HPP

#include <vector>

#define TINYTEST_EXECUTE tinytest::TinyTest::execute()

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

    private:
        TinyTest() {}

        std::vector<Bundle const*> m_bundles{};
    };

}

#endif
