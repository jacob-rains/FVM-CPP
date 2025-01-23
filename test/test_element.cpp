#ifndef TEST_ELEMENT_CPP_
#define TEST_ELEMENT_CPP_

#include "test_common.hpp"

static void
test_element_to_string() {
    std::string test = E1.to_string();
}

static void
test_element() {
    std::cout << "========= test_element =========" << std::endl;
    RUN_TEST(test_element_to_string);
}

#ifndef TEST_EXCLUDE_MAIN
int 
main(void) {
    test_element();
    return 0;
}
#endif // TEST_EXCLUDE_MAIN

#endif // TEST_ELEMENT_CPP_