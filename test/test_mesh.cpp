// #define PRINT_RESULTS
#include "test_common.hpp"

static void
test_mesh_to_string() {
    TEST_DMSG(M1);
}

int 
main(void) {
    std::cout << "========= test_mesh =========" << std::endl;
    test_mesh_to_string();
    std::cout << "===== test_mesh: PASSED =====" << std::endl;

    return 0;
}
