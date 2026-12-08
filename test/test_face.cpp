// test_face.cpp: Source file containing unit tests for fvm_face.cpp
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
#ifndef TEST_FACE_CPP_
#define TEST_FACE_CPP_

#include "test_common.hpp"

using FVM::Point;
using FVM::is_close;
using FVM::fp_t;

static void
test_face_to_string() {
    std::string test = F1.to_string();
}

static void
test_face_get() {
    const Point test = F1.get(1);
    const Point ans = P2;
    assert_close(test, ans);
}

static void
test_face_area() {
    const fp_t test = F1.area();
    const fp_t ans = 0.9744291238209714;
    assert_close(test, ans);
}

static void
test_face_centroid(void) {
    const Point test = F1.centroid();
    const Point ans(-0.29666449, 0.46403745, 0.25251009);
    assert_close(test, ans);
}

static void
test_face_Sf(void) {
    const Point test = F1.Sf();
    const Point ans(-0.28907852, 0.45217161, 0.24605318);
    assert_close(test, ans);
}

static void
test_face() {
    std::cout << "========= test_face =========" << std::endl;
    RUN_TEST(test_face_to_string);
    RUN_TEST(test_face_get);
    RUN_TEST(test_face_to_string);
    RUN_TEST(test_face_area);
    RUN_TEST(test_face_centroid);
    RUN_TEST(test_face_Sf);
}

#ifndef TEST_EXCLUDE_MAIN
int 
main(void) {
    test_face();
    return 0;
}
#endif // TEST_EXCLUDE_MAIN

#endif // TEST_FACE_CPP_
