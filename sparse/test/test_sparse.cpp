#include "testing.hpp"
#include "sparse.hpp"

using Sparse::size_t; // sparse.hpp
using Sparse::Matrix; // sparse.hpp

static const size_t nrows = 10;
static const size_t ncols = 13;

void
test_get() {
    Matrix<double> m(nrows, ncols);
    m.set(3, 4, 1.5);
    assert_equal(m.get(3, 4), 1.5);
}

int main() {
    std::cout << "========= test_sparse.cpp =========" << std::endl;
    RUN_TEST(test_get);
    return 0;
}