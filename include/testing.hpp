// testing.hpp: Header file defining operations useful for running unit tests.
//
// Copyright (C) 2026  Jacob Rains
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published
// by the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.
#ifndef TESTING_HPP_
#define TESTING_HPP_

#define RUN_TEST(...) run_test(__VA_ARGS__, #__VA_ARGS__);

#include <iostream>
#include <stdexcept>
#include <vector>
#include <cmath>
#include <limits>
#include "fvm_basic.hpp"

// Method used to print any vector overloading the << operator
template<class T>
static std::ostream&
operator<<(std::ostream& stream, const std::vector<T> v) {
    for (std::size_t i = 0; i < v.size() - 1; i++) {
        stream << v[i] << ",\n";
    }
    stream << v[v.size() - 1];
    return stream;
}

// Runs a test function, printing out its name and it success status.
// If the test fails, describe the error that caused it.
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

// Method used to compare two vectors by their elements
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

// Tests if two numbers are close in value
template<class T, class U>
static constexpr bool
is_close(const T x, const U y) {
    return (std::fabs(x - y) < 10 * std::numeric_limits<float>::epsilon());
}

// Tests if two vectors are close by checking is_close for its components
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

// Assertion that throws a runtime error if x != y
template<class T, class U>
void
assert_equal(const T x, const U y, const std::string errmsg = "x != y") {
    if (!(x == y)) {
        throw std::runtime_error(errmsg);
    }
}

// Assertion that throws a runtime error if x is not close to y
template<class T, class U>
void
assert_close(const T x, const U y, const std::string errmsg = "x is far from y") {
    if (!is_close(x, y)) {
        throw std::runtime_error(errmsg);
    }
}

#endif // TESTING_HPP_
