#ifndef TEST_FACE_CPP_
#define TEST_FACE_CPP_

#include "test_common.hpp"

using FVM::Point;
using FVM::is_close;
using FVM::fp_t;

static void
test_face_to_string() {
    std::string test = F1.to_string();
}

static void
test_face_get() {
    const Point test = F1.get(1);
    const Point ans = P2;
    assert_close(test, ans);
}

static void
test_face_area() {
    const fp_t test = F1.area();
    const fp_t ans = 0.9744291238209714;
    assert_close(test, ans);
}

static void
test_face_centroid(void) {
    const Point test = F1.centroid();
    const Point ans(-0.29666449, 0.46403745, 0.25251009);
    assert_close(test, ans);
}

static void
test_face_Sf(void) {
    const Point test = F1.Sf();
    const Point ans(-0.28907852, 0.45217161, 0.24605318);
    assert_close(test, ans);
}

static void
test_face() {
    std::cout << "========= test_face =========" << std::endl;
    RUN_TEST(test_face_to_string);
    RUN_TEST(test_face_get);
    RUN_TEST(test_face_to_string);
    RUN_TEST(test_face_area);
    RUN_TEST(test_face_centroid);
    RUN_TEST(test_face_Sf);
}

#ifndef TEST_EXCLUDE_MAIN
int 
main(void) {
    test_face();
    return 0;
}
#endif // TEST_EXCLUDE_MAIN

#endif // TEST_FACE_CPP_