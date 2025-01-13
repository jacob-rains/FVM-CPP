#include <iostream>
#include "fvm.hpp"

using namespace FVM;

static const Point P1(3, 4, 5);
static const Point P2(1, 2, 3);

int main(int argc, char* argv[]) {
    std::cout << (P1 + P2).to_string() << std::endl;

    return 0;
}