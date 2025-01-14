// Defined because the fvm_io header doesn't need to be included for these tests
#define FVM_IO_HPP_
#include "test_common.hpp"

using FVM::Point;
using FVM::is_close;
using FVM::fp_t;

static void
test_face_to_string() {
    TEST_DMSG("test_face_to_string:");
    TEST_DMSG(F1);
}

static void
test_face_get() {
    const Point test = F1.get(1);
    const Point ans = P2;
    TEST_DMSG("test_face_get:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_face_area() {
    const fp_t test = F1.area();
    const fp_t ans = 0.9744291238209714;
    TEST_DMSG("test_face_area:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_face_centroid(void) {
    const Point test = F1.centroid();
    const Point ans(-0.29666449, 0.46403745, 0.25251009);
    TEST_DMSG("test_face_centroid:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

static void
test_face_Sf(void) {
    const Point test = F1.Sf();
    const Point ans(-0.28907852, 0.45217161, 0.24605318);
    TEST_DMSG("test_face_Sf:");
    TEST_DMSG(test);
    assert((int) is_close(test, ans));
}

int 
main(void) {
    std::cout << "========= test_face =========" << std::endl;
    test_face_to_string();
    test_face_get();
    test_face_to_string();
    test_face_area();
    test_face_centroid();
    test_face_Sf();
    std::cout << "===== test_face: PASSED =====" << std::endl;

    return 0;
}
