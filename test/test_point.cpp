// Defined because the fvm_io header doesn't need to be included for these tests
#define FVM_IO_HPP_
#include "test_common.hpp"

using FVM::Point;
using FVM::is_close;
using FVM::fp_t;

static void
test_point_add(void) {
    const Point test = P1 + P2;
    const Point ans(-0.04624393, 0.80416916, -0.57935931);
    TEST_DMSG("test_point_add:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_scalar_add(void) {
    const Point test = S1 + P1;
    const Point ans(0.13490417, 0.99608281, 0.62732075);
    TEST_DMSG("test_scalar_add:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_point_sub(void) {
    const Point test = P1 - P2;
    const Point ans(-1.18767827, -0.31573407, 0.33027027);
    TEST_DMSG("test_point_sub:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_scalar_sub(void) {
    const Point test_1 = P1 - S1;
    const Point test_2 = S1 - P1;
    const Point ans(-1.36882637, -0.50764773, -0.87640979);
    TEST_DMSG("test_scalar_sub:");
    TEST_DMSG(test_1);
    TEST_DMSG(test_2);
    assert((int) is_close(test_1, ans));
    assert((int) is_close(test_2, -ans));
}

static void
test_scalar_mul(void) {
    const Point test = S1 * P1;
    const Point ans(-0.46387162, 0.18361869, -0.0936407);
    TEST_DMSG("test_scalar_mul:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_scalar_div(void) {
    const Point test_1 = P1 / S1;
    const Point test_2 = S1 / P1;
    const Point ans_1(-0.82057401, 0.32481556, -0.16564739);
    const Point ans_2(-1.21865912, 3.0786702, -6.03691963);
    TEST_DMSG("test_scalar_div:");
    TEST_DMSG(test_1);
    TEST_DMSG(test_2);
    assert((int) is_close(test_1, ans_1));
    assert((int) is_close(test_2, ans_2));
}

static void
test_norm(void) {
    const fp_t test = norm(P1);
    const fp_t ans = 0.6751255763147026;
    TEST_DMSG("test_norm:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_dot(void) {
    const fp_t test = dot(P1, P2);
    const fp_t ans = -0.1587155930292082;
    TEST_DMSG("test_dot:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_cross(void) {
    const Point test = cross(P1, P2);
    const Point ans(-0.04133484, -0.35168273, -0.48484751);
    TEST_DMSG("test_cross:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

int 
main(void) {
    std::cout << "========= test_point =========" << std::endl;
    test_point_add();
    test_point_sub();
    test_scalar_add();
    test_scalar_sub();
    test_scalar_mul();
    test_scalar_div();
    test_norm();
    test_dot();
    test_cross();
    std::cout << "===== test_point: PASSED =====" << std::endl;

    return 0;
}
