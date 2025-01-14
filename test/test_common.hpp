// I'm aware that it isn't all randomized, but perfection is the enemy of progress
#ifndef TEST_COMMON_HPP_
#define TEST_COMMON_HPP_

#ifdef PRINT_RESULTS
    #define TEST_DMSG(...) std::cout << __VA_ARGS__ << std::endl;
#else
    #define TEST_DMSG(...)
#endif // PRINT_RESULTS

#include <cassert>
#include <iostream>
#include "fvm.hpp"

static FVM::Point P1(-0.6169611, 0.24421754, -0.12454452); // Point 0
static FVM::Point P2(0.57071717, 0.55995162, -0.45481479); // Point 1
static FVM::Point P3(-0.44707149, 0.60374436, 0.91627871); // Point 2
static FVM::Point P4(-0.88436546, 0.50199025, 1.08805746); // Point 3

// Construct face from point indices
static std::vector<FVM::idx_t> F1_vec = {0, 1, 2, 3};
static FVM::Face tmp_F1(0, F1_vec);
// Construct element from face index
static std::vector<FVM::idx_t> E1_vec = {0};
static FVM::Element tmp_E1(0, E1_vec);
// Construct object arrays for mesh (note that this copies the existing objects)
// so any changes done to these or the mesh that uses them won't be propagated
static std::vector<FVM::Point> points = {P1, P2, P3, P4};
static std::vector<FVM::Face> faces = {tmp_F1};
static std::vector<FVM::Element> elements = {tmp_E1};

// Construct mesh
static FVM::Mesh M1(3, points, faces, elements);
static const FVM::Face& F1 = M1.faces()[0];
static const FVM::Element& E1 = M1.elements()[0];
static const FVM::fp_t S1 = 0.7518652694841894;

// Useful helper functions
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

template<class T>
static bool
vectors_close(const std::vector<T>& v1, const std::vector<T>& v2) {
    if (v1.size() != v2.size()) {
        return false;
    }
    for (size_t i = 0; i < v1.size(); i++) {
        if (!is_close(v1[i], v2[i])) {
            return false;
        }
    }
    return true;
}

template<class T>
static std::ostream&
operator<<(std::ostream& stream, const std::vector<T> v) {
    for (FVM::idx_t i = 0; i < v.size() - 1; i++) {
        stream << v[i] << ",\n";
    }
    stream << v[v.size() - 1];
    return stream;
}

#endif // TEST_COMMON_HPP_