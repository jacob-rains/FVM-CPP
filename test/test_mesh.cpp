#ifndef TEST_MESH_CPP_
#define TEST_MESH_CPP_
#include "test_common.hpp"

using FVM::Mesh; // "fvm.hpp"
using FVM::INDENT;

static const std::string POLYMESH_DIR = "inputs/nonOrthogonal/constant/polyMesh/";

static void
test_mesh_to_string() {
    const Mesh M = read_polyMesh(POLYMESH_DIR);
    std::string result = M.to_string();
    std::string ans = "Mesh 0: 12 Points, 11 Faces, 2 Elements {\n"
                      + INDENT + "Element 0: {\n"
                      + INDENT + INDENT + "Face 0\n"
                      + INDENT + INDENT + "Face 1\n"
                      + INDENT + INDENT + "Face 3\n"
                      + INDENT + INDENT + "Face 4\n"
                      + INDENT + INDENT + "Face 5\n"
                      + INDENT + INDENT + "Face 6\n"
                      + INDENT + INDENT + "Face 9\n"
                      + INDENT + "}\n"
                      + INDENT + "Element 1: {\n"
                      + INDENT + INDENT + "Face 2\n"
                      + INDENT + INDENT + "Face 7\n"
                      + INDENT + INDENT + "Face 8\n"
                      + INDENT + INDENT + "Face 10\n"
                      + INDENT + INDENT + "Face 0\n"
                      + INDENT + "}\n"
                      +"}";
    assert_equal(result, ans);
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

#endif // TEST_MESH_CPP_