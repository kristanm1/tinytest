find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(TINYTEST_CI_TEST_RUNNER "../../test_runners/test_ci.py")

add_subdirectory(pass)
add_subdirectory(fail)
add_subdirectory(todo)
add_subdirectory(todofail)
