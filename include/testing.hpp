#ifndef TESTING_HPP_
#define TESTING_HPP_

#define RUN_TEST(...) run_test(__VA_ARGS__, #__VA_ARGS__);

#include <iostream>
#include <stdexcept>

static void
run_test(void(*test)(), const char* test_name) {
    std::cout << "test " << test_name << ": ";
    try {
        test();
        std::cout << "SUCCESS" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "FAILED (" << e.what() << ")" << std::endl;
    }
}

template<class T, class U>
static inline void
assert_equal(const T x, const U y) {
    if (!(x == y)) {
        throw std::runtime_error("Assertion failed");
    }
}

#endif // TESTING_HPP_