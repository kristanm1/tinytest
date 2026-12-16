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

    class TestCase
    {
        friend class Bundle;
    public:
        using Function = bool(*)(void);

        TestCase(Bundle& bundle, char const* name, Function function);

    private:
        char const* m_name;
        Function    m_function;
    };

    class Bundle
    {
        friend class TestCase;
        friend class TinyTest;
    public:
        Bundle(char const* name);

        bool execute(Options const& options) const;

        static char const* resultLabel(bool result);

    private:
        using showFunc_t = bool(*)(TestCase const*);
        
        bool execute(showFunc_t func)  const;

        char const*                  m_name;
        std::vector<TestCase const*> m_tests{};
    };

}

#endif
