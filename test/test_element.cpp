#include "fvm_basic.hpp"
#include "test_common.hpp"

using namespace FVM;

static void
test_element_to_string() {
    TEST_DMSG(E1);
}

int 
main(void) {
    std::cout << "========= test_element =========" << std::endl;
    M1.process();
    test_element_to_string();
    std::cout << "===== test_element: PASSED =====" << std::endl;

    return 0;
}
