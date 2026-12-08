// test_mesh.cpp: Source file containing unit tests for fvm_mesh.cpp
//
// Copyright (C) 2026  Jacob Rains
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published
// by the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.
#ifndef TEST_MESH_CPP_
#define TEST_MESH_CPP_
#include "test_common.hpp"

using FVM::Mesh; // "fvm.hpp"
using FVM::INDENT;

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
