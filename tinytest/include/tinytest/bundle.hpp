#ifndef TINYTEST_BUNDLE_HPP
#define TINYTEST_BUNDLE_HPP

#include <vector>

#define TINYTEST_STRINGIFY_IMP(x) #x
#define TINYTEST_STRINGIFY_NAME(name) TINYTEST_STRINGIFY_IMP(name)

#define TINYTEST_BUNDLE(bundle_name)                                                   \
    static tinytest::Bundle bundle_##bundle_name{TINYTEST_STRINGIFY_NAME(bundle_name)}

#define TINYTEST_TEST_PROTOTYPE(bundle_name, test_name) \
    static void test_##bundle_name##_##test_name(tinytest::TestCase& testCase)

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

#define TINYTEST_REQUIRE(expression)                                  \
    if (expression) { testCase.setResult(tinytest::Result::Passed); } \
    else { testCase.setResult(tinytest::Result::Failed); return; }

#define TINYTEST_REQUIRE_THROW(expression, exception)                \
    { bool caught = false;                                           \
    try { (expression); } catch(exception const&) { caught = true; } \
    if (caught) { testCase.setResult(tinytest::Result::Passed); }    \
    else { testCase.setResult(tinytest::Result::Failed); return; }}

namespace tinytest
{

    struct Options;
    class Bundle;

    enum class Result
    {
        Empty,
        Passed,
        Failed,
    };

    class TestCase
    {
        friend class Bundle;
    public:

        using function_t = void(*)(TestCase& context);
        TestCase(Bundle& bundle, char const* name, function_t function);

        bool isFirstBundle()     const;
        bool isBundleDisplayed() const;
        bool isPass()            const;

        void setResult(Result result) { m_result = result; }
        void run()                    { m_function(*this); }
        void display() const;

    private:
        Bundle&     m_bundle;
        char const* m_name;
        function_t  m_function;
        Result      m_result = Result::Empty;
    };

    namespace Labels
    {
        char const* result(Result result);
    }

    class Bundle
    {
        friend class TestCase;
        friend class TinyTest;
    public:
        Bundle(char const* name);

        char const* getName() const { return m_name; }

        void run();
        void display() const;

        Result result() const;

    private:
        using display_t = void(*)(TestCase const*);
        void run(display_t callback);

        char const*            m_name;
        std::vector<TestCase*> m_tests{};
        unsigned               m_passedCount = 0;
        unsigned               m_emptyCount  = 0;
        bool                   m_displayed   = false;
    };

}

#endif
