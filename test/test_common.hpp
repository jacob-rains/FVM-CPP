// I'm aware that it isn't all randomized, but perfection is the enemy of progress
#ifndef TEST_COMMON_HPP_
#define TEST_COMMON_HPP_
// #define PRINT_RESULTS

#ifdef PRINT_RESULTS
    #define TEST_DMSG(x) std::cout << (x) << std::endl;
#else
    #define TEST_DMSG(x)
#endif // PRINT_RESULTS

#include <cassert>
#include <iostream>
#include "fvm.hpp"

static FVM::Point P1(-0.6169611, 0.24421754, -0.12454452);
static FVM::Point P2(0.57071717, 0.55995162, -0.45481479);
static FVM::Point P3(-0.44707149, 0.60374436, 0.91627871);
static FVM::Point P4(-0.88436546, 0.50199025, 1.08805746);
static std::vector<FVM::Point*> F1_vec = {&P1, &P2, &P3, &P4};
static FVM::Face F1(0, F1_vec);
static std::vector<FVM::Face*> E1_vec = {&F1};
static FVM::Element E1(0, E1_vec);
static std::vector<FVM::Element*> M1_vec = {&E1};
static FVM::Mesh M1(0, M1_vec);
static const double S1 = 0.7518652694841894;

#endif // TEST_COMMON_HPP_