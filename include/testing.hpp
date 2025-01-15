#ifndef TESTING_HPP_
#define TESTING_HPP_

#define RUN_TEST(...) run_test(__VA_ARGS__, #__VA_ARGS__);

#include <iostream>
#include <stdexcept>
#include <vector>
#include <cmath>
#include <limits>

template<class T>
static std::ostream&
operator<<(std::ostream& stream, const std::vector<T> v) {
    for (std::size_t i = 0; i < v.size() - 1; i++) {
        stream << v[i] << ",\n";
    }
    stream << v[v.size() - 1];
    return stream;
}

void
run_test(void(*test)(), const std::string test_name) {
    std::cout << "test " << test_name << ": ";
    try {
        test();
        std::cout << "PASS" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "FAIL (" << e.what() << ")" << std::endl;
    }
}

template<class T, class U>
bool
operator==(std::vector<T>& v1, std::vector<U>& v2) {
    if (v1.size() != v2.size()) {
        return false;
    }
    bool result = true;
    for (std::size_t i = 0; i < v1.size(); i++) {
        result &= (v1[i] == v2[i]);
    }
    return result;
}

template<class T, class U>
static constexpr bool
is_close(const T x, const U y) {
    return (std::fabs(x - y) < 10 * std::numeric_limits<float>::epsilon());
}

template<class T, class U>
bool
is_close(const std::vector<T>& v1, const std::vector<U>& v2) {
    if (v1.size() != v2.size()) {
        return false;
    }
    bool result = true;
    for (std::size_t i = 0; i < v1.size(); i++) {
        result &= is_close(v1[i], v2[i]);
    }
    return result;
}

template<class T, class U>
void
assert_equal(const T x, const U y, const std::string errmsg = "x != y") {
    if (!(x == y)) {
        throw std::runtime_error(errmsg);
    }
}

template<class T, class U>
void
assert_close(const T x, const U y, const std::string errmsg = "x is far from y") {
    if (!is_close(x, y)) {
        throw std::runtime_error(errmsg);
    }
}

#endif // TESTING_HPP_