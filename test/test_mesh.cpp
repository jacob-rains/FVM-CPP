#include "fvm_basic.hpp"
#include "test_common.hpp"

using namespace FVM;

static void
test_mesh_to_string() {
    TEST_DMSG(M1);
}

int 
main(void) {
    std::cout << "========= test_mesh =========" << std::endl;
    M1.process();
    test_mesh_to_string();
    std::cout << "===== test_mesh: PASSED =====" << std::endl;

    return 0;
}
