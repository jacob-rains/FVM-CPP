#include "testing.hpp"
#include "sparse.hpp"

using Sparse::size_t; // sparse.hpp
using Sparse::Matrix; // sparse.hpp

void
test_set_and_get() {
    const size_t nrows = 10;
    const size_t ncols = 13;
    Matrix<double> m(nrows, ncols);
    m.set(3, 4, 1.5);
    assert_equal(m.get(3, 4), 1.5);
}

void
test_to_string() {
    const size_t nrows = 10;
    const size_t ncols = 13;
    Matrix<double> m(nrows, ncols);
    m.set(3, 4, 1.5);
    const std::string test = m.to_string();
    const std::string ans = "(3, 4): 1.500000\n";
    assert_equal(test, ans);
}

void
test_gemv() {
    const size_t nrows = 10;
    const size_t ncols = 13;
    Matrix<double> A(nrows, ncols);
    A.set(1, 1, 0.840717255983663); A.set(4, 1, 0.929263623187228);
    A.set(4, 2, 0.349983765984809); A.set(7, 3, 0.351659507062997);
    A.set(9, 3, 0.585264091152724); A.set(1, 4, 0.254282178971531);
    A.set(7, 6, 0.830828627896291); A.set(1, 7, 0.814284826068816);
    A.set(4, 7, 0.196595250431208); A.set(2, 9, 0.243524968724989);
    A.set(6, 9, 0.251083857976031); A.set(6, 11, 0.616044676146639);
    A.set(6, 12, 0.473288848902729);
    const std::vector<double> x = {
        0.779167230102011, 0.934010684229183, 0.129906208473730, 
        0.568823660872193, 0.469390641058206, 0.011902069501241,
        0.337122644398882, 0.162182308193243, 0.794284540683907,
        0.311215042044805, 0.528533135506213, 0.165648729499781,
        0.601981941401637
    };
    const std::vector<double> test = A * x;
    const std::vector<double> ans = {
        0, 1.036659167120280, 0.075788633380707, 0, 0.945291488083598,
        0, 0.465099431441788, 0.480123392266776, 0, 0.332912062906529
    };
    assert_close(test, ans);
}

int main() {
    std::cout << "========= test_sparse.cpp =========" << std::endl;
    RUN_TEST(test_set_and_get);
    RUN_TEST(test_to_string);
    RUN_TEST(test_gemv);
    return 0;
}