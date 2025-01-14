// Defined because the fvm_io header doesn't need to be included for these tests
#define FVM_IO_HPP_
#include "test_common.hpp"

static void
test_element_to_string() {
    TEST_DMSG(E1);
}

int 
main(void) {
    std::cout << "========= test_element =========" << std::endl;
    test_element_to_string();
    std::cout << "===== test_element: PASSED =====" << std::endl;

    return 0;
}
