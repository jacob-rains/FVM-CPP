// fvm_basic.cpp: Header file defining basic operations used in many source files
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
#ifndef FVM_BASIC_HPP_
#define FVM_BASIC_HPP_

#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <typeinfo>

// If FVM_DISABLE_INLINING is defined, turn off inlining.
#ifdef FVM_DISABLE_INLINING
    #define FVM_INLINE
#else
    #define FVM_INLINE inline
#endif // FVM_DISABLE_INLINING

// If FVM_DISABLE_CONSTEXPR is defined, turn off constexpr.
#ifdef FVM_DISABLE_CONSTEXPR
    #define FVM_CONSTEXPR
#else
    #define FVM_CONSTEXPR constexpr
#endif // FVM_DISABLE_CONSTEXPR

namespace FVM {

/* Typedefs */
// Unsigned index type
typedef std::size_t idx_t;
// Signed index type
typedef std::ptrdiff_t sidx_t;
// Floating-point type for all floating-point calculations
typedef double fp_t;

// Indent used in to_string functions
static const std::string INDENT = "\t";

// Squares a number
static FVM_CONSTEXPR fp_t
sqr(const fp_t x) {
    return x * x;
}

// Checks if two numbers are close
static FVM_CONSTEXPR bool
is_close(const fp_t x, const fp_t y) {
    return (std::fabs(x - y) < 10 * std::numeric_limits<float>::epsilon());
}

// Check if a vector contains a particular element
template<class T>
static bool
contains(const std::vector<T>& arr, const T val) {
    auto it = std::find(arr.begin(), arr.end(), val);
    return it != arr.end();
}
// Checks if two vectors contain the same elements in the same order
template<class T>
static bool
vectors_equal(const std::vector<T>& v1, const std::vector<T>& v2) {
    if (v1.size() != v2.size()) {
        return false;
    }
    for (size_t i = 0; i < v1.size(); i++) {
        if (v1[i] != v2[i]) {
            return false;
        }
    }
    return true;
}

}

#endif // FVM_BASIC_HPP_
