#ifndef TEST_POINT_CPP_
#define TEST_POINT_CPP_

#include "test_common.hpp"

using FVM::Point;
using FVM::is_close;
using FVM::fp_t;

static void
test_point_add(void) {
    const Point test = P1 + P2;
    const Point ans(-0.04624393, 0.80416916, -0.57935931);
    assert_close(test, ans);
}

static void
test_scalar_add(void) {
    const Point test = S1 + P1;
    const Point ans(0.13490417, 0.99608281, 0.62732075);
    assert_close(test, ans);
}

static void
test_point_sub(void) {
    const Point test = P1 - P2;
    const Point ans(-1.18767827, -0.31573407, 0.33027027);
    assert_close(test, ans);
}

static void
test_scalar_sub(void) {
    const Point test_1 = P1 - S1;
    const Point test_2 = S1 - P1;
    const Point ans(-1.36882637, -0.50764773, -0.87640979);
    assert_close(test_1, ans);
    assert_close(test_2, -ans);
}

static void
test_scalar_mul(void) {
    const Point test = S1 * P1;
    const Point ans(-0.46387162, 0.18361869, -0.0936407);
    assert_close(test, ans);
}

static void
test_scalar_div(void) {
    const Point test_1 = P1 / S1;
    const Point test_2 = S1 / P1;
    const Point ans_1(-0.82057401, 0.32481556, -0.16564739);
    const Point ans_2(-1.21865912, 3.0786702, -6.03691963);
    assert_close(test_1, ans_1);
    assert_close(test_2, ans_2);
}

static void
test_norm(void) {
    const fp_t test = norm(P1);
    const fp_t ans = 0.6751255763147026;
    assert_close(test, ans);
}

static void
test_dot(void) {
    const fp_t test = dot(P1, P2);
    const fp_t ans = -0.1587155930292082;
    assert_close(test, ans);
}

static void
test_cross(void) {
    const Point test = cross(P1, P2);
    const Point ans(-0.04133484, -0.35168273, -0.48484751);
    assert_close(test, ans);
}

static void
test_point() {
    std::cout << "========= test_point =========" << std::endl;
    RUN_TEST(test_point_add);
    RUN_TEST(test_point_sub);
    RUN_TEST(test_scalar_add);
    RUN_TEST(test_scalar_sub);
    RUN_TEST(test_scalar_mul);
    RUN_TEST(test_scalar_div);
    RUN_TEST(test_norm);
    RUN_TEST(test_dot);
    RUN_TEST(test_cross);
}

#ifndef TEST_EXCLUDE_MAIN
int 
main(void) {
    test_point();
    return 0;
}
#endif // TEST_EXCLUDE_MAIN

#endif // TEST_POINT_CPP_