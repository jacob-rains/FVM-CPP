#ifndef FVM_UTILS_HPP_
#define FVM_UTILS_HPP_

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

}

#endif // FVM_UTILS_HPP_