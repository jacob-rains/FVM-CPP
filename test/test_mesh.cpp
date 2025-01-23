#include "test_common.hpp"

static void
test_mesh_to_string() {
    std::string test = M1.to_string();
    // std::cout << M1 << std::endl;
}

static void
test_mesh() {
    std::cout << "========= test_mesh =========" << std::endl;
    RUN_TEST(test_mesh_to_string);
}

#ifndef TEST_EXCLUDE_MAIN
int 
main(void) {
    test_mesh();
    return 0;
}
#endif // TEST_EXCLUDE_MAIN
