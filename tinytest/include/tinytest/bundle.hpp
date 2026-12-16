#ifndef TT_BUNDLE_HPP
#define TT_BUNDLE_HPP

#include <vector>

#define TINYTEST_STRINGIFY_IMP(x) #x
#define TINYTEST_STRINGIFY_NAME(name) TINYTEST_STRINGIFY_IMP(name)

#define TINYTEST_BUNDLE(bundle_name) \
    static tinytest::Bundle bundle_##bundle_name{TINYTEST_STRINGIFY_NAME(bundle_name)}

#define TINYTEST_TEST_PROTOTYPE(bundle_name, test_name) \
    static bool test_##bundle_name##_##test_name()

#define TINYTEST_TESTCASE(bundle_name, test_name) \
    static tinytest::TestCase                     \
    testcase_##bundle_name##_##test_name{         \
        bundle_##bundle_name,                     \
        TINYTEST_STRINGIFY_NAME(test_name),       \
        &test_##bundle_name##_##test_name}

#define TINYTEST_TEST(bundle_name, test_name)        \
    TINYTEST_TEST_PROTOTYPE(bundle_name, test_name); \
    TINYTEST_TESTCASE(bundle_name, test_name);       \
    TINYTEST_TEST_PROTOTYPE(bundle_name, test_name)

namespace tinytest
{

    struct Options;
    class Bundle;

    namespace Labels
    {
        char const* result(bool result);
    }

    class TestCase
    {
    public:
        using function_t = bool(*)(void);
        TestCase(Bundle& bundle, char const* name, function_t function);

        bool isFirstBundle()   const;
        bool isBundleSeparated() const;
        void separate()        const;

        bool run()                const { return m_function(); }
        void display(bool result) const;

    private:
        Bundle&     m_bundle;
        char const* m_name;
        function_t  m_function;
    };

    class Bundle
    {
        friend class TestCase;
        friend class TinyTest;
    public:
        Bundle(char const* name);

        void run(Options const& options);
        void display()   const;
        bool result()    const { return m_tests.size() == m_passedCount; }

    private:
        using display_t = bool(*)(TestCase const*, bool result);
        void run(display_t callback);

        char const*                  m_name;
        std::vector<TestCase const*> m_tests{};
        unsigned                     m_passedCount = 0;
        bool                         m_separated   = false;
    };

}

#endif
