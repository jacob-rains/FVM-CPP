// test_io.cpp: Source file containing unit tests for fvm_io.cpp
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
#ifndef TEST_IO_CPP_
#define TEST_IO_CPP_

#include "test_common.hpp"
#include "fvm_io.hpp"

using FVM::idx_t;           // fvm.hpp
using FVM::Point;           // fvm.hpp
using FVM::Face;            // fvm.hpp
using FVM::Element;         // fvm.hpp
using FVM::Mesh;            // fvm.hpp
using FVM::FLOAT_PATTERN;   // fvm_io.hpp
using FVM::vectors_equal;

static const boost::regex FLOAT_REGEX(FLOAT_PATTERN);
static const std::vector<Point> NONORTHOGONAL_POINTS = {  
    Point(0, 1, 1),
    Point(0.5, 3, 1),
    Point(2.5, 4, 1),
    Point(3.5, 1.5, 1),
    Point(2, 0, 1),
    Point(6.75, 5, 1),
    Point(0, 1, 0),
    Point(0.5, 3, 0),
    Point(2.5, 4, 0),
    Point(3.5, 1.5, 0),
    Point(2, 0, 0),
    Point(6.75, 5, 0)
};
static const std::vector<Face> NONORTHOGONAL_FACES = {
    Face(0, {2, 3, 9, 8}),
    Face(1, {0, 4, 3, 2, 1}),
    Face(2, {2, 3, 5}),
    Face(3, {0, 1, 7, 6}),
    Face(4, {1, 2, 8, 7}),
    Face(5, {3, 4, 10, 9}),
    Face(6, {4, 0, 6, 10}),
    Face(7, {5, 3, 9, 11}),
    Face(8, {2, 5, 11, 8}),
    Face(9, {6, 7, 8, 9, 10}),
    Face(10, {11, 9, 8})
};
// Both elements share face 0
static const std::vector<Element> NONORTHOGONAL_ELEMENTS = {
    Element(0, {0, 1, 3, 4, 5, 6, 9}),
    Element(1, {2, 7, 8, 10, 0})
};
static const std::vector<idx_t> NONORTHOGONAL_OWNERS = {
    0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1
};
static const std::vector<idx_t> NONORTHOGONAL_NEIGHBORS = {
    1
};

static const Mesh NONORTHOGONAL_MESH(
    0,
    NONORTHOGONAL_POINTS, 
    NONORTHOGONAL_FACES,
    NONORTHOGONAL_ELEMENTS, 
    NONORTHOGONAL_OWNERS,
    NONORTHOGONAL_NEIGHBORS
);

static bool
match_regex_patterns(std::string file) {
    std::vector<std::string> matches;
    std::string line;

    std::ifstream infile(file);
    
    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            matches = match_all_regex(FLOAT_REGEX, line);
        }
        infile.close();
    } else {
        return false;
    }

    return true;
}

static void
test_regex() {
    const std::string filepath = INPUT_DIR;
    const std::string filename = "regextest.txt";
    const bool test = match_regex_patterns(filepath + filename);
    assert((int) test);
}

static void
test_read_points_file() {
    const std::vector<Point> result = read_points_file(POLYMESH_DIR);
    const std::vector<Point>& ans = NONORTHOGONAL_POINTS;
    assert_close(result, ans);
}

static void
test_read_faces_file() {
    const std::vector<Face> result = read_faces_file(POLYMESH_DIR);
    const std::vector<Face>& ans = NONORTHOGONAL_FACES;
    assert_equal(result, ans);
}

static void
test_read_owner_file() {
    const std::vector<idx_t> result = read_owner_file(POLYMESH_DIR);
    const std::vector<idx_t>& ans = NONORTHOGONAL_OWNERS;
    assert_equal(result, ans);
}

static void
test_read_neighbor_file() {
    const std::vector<idx_t> result = read_neighbor_file(POLYMESH_DIR);
    const std::vector<idx_t>& ans = NONORTHOGONAL_NEIGHBORS;
    assert_equal(result, ans);
}

static void
test_read_polyMesh() {
    const Mesh result = read_polyMesh(POLYMESH_DIR);
    const Mesh& ans = NONORTHOGONAL_MESH;
    assert_equal(result, ans);
}

static void
test_io() {
    std::cout << "========= test_io =========" << std::endl;
    RUN_TEST(test_regex);
    RUN_TEST(test_read_points_file);
    RUN_TEST(test_read_faces_file);
    RUN_TEST(test_read_owner_file);
    RUN_TEST(test_read_neighbor_file);
    RUN_TEST(test_read_polyMesh);
}

#ifndef TEST_EXCLUDE_MAIN
int
main(void) {
    test_io();
    return 0;
}
#endif // TEST_EXCLUDE_MAIN

#endif // TEST_IO_CPP_
