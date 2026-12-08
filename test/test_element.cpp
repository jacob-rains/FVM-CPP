// test_element.cpp: Source file containing unit tests for fvm_element.cpp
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
