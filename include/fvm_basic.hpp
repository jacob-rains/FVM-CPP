#ifndef FVM_UTILS_HPP_
#define FVM_UTILS_HPP_

#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <typeinfo>

// Preprocessor define to turn on/off inlining to compare performance
#define FVM_INLINE inline

namespace FVM {

/* Typedefs */
// Unsigned index type
typedef std::size_t idx_t;
// Signed index type
typedef std::ptrdiff_t sidx_t;
// Floating-point type
typedef double fp_t;

// Indent used in to_string functions
static const std::string INDENT = "\t";

// Squares a number
static constexpr fp_t
sqr(const fp_t x) {
    return x * x;
}

// Checks if two numbers are close
static constexpr bool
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