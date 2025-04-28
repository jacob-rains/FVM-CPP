#define TEST_EXCLUDE_MAIN
#define INPUT_DIR_DEFINED

#include <string>
static const std::string INPUT_DIR = "test/inputs/";

#include "test_point.cpp"
#include "test_face.cpp"
#include "test_element.cpp"
#include "test_mesh.cpp"
#include "test_io.cpp"

int
main(int argc, char* argv[]) {
    test_point();
    test_face();
    test_element();
    test_mesh();
    test_io();

    return 0;
}
