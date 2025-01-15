#include "test_common.hpp"

static void
test_element_to_string() {
    std::string test = E1.to_string();
}

int 
main(void) {
    std::cout << "========= test_element =========" << std::endl;
    RUN_TEST(test_element_to_string);

    return 0;
}
