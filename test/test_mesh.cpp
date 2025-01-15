#include "test_common.hpp"

static void
test_mesh_to_string() {
    std::string test = M1.to_string();
}

int 
main(void) {
    std::cout << "========= test_mesh =========" << std::endl;
    RUN_TEST(test_mesh_to_string);

    return 0;
}
