#ifndef SPARSE_HPP_
#define SPARSE_HPP_

#include <vector>
#include <unordered_map>
#include <utility>
#include <tuple>
#include <string>

namespace Sparse {

typedef std::size_t size_t;

// Take 2-D subscript and convert to 1-D index
constexpr size_t
sub_2_ind(const size_t row, const size_t col, const size_t ncols) {
    return row * ncols + col;
}

// Take 1-D index and convert to 2-D subscript
constexpr std::pair<size_t, size_t>
ind_2_sub(const size_t ind, const size_t ncols) {
    return std::make_pair(ind / ncols, ind % ncols);
}

template<class T>
class Matrix {
public:
    /* Constructors */
    Matrix(const size_t nrows_, const size_t ncols_)
    : nrows_(nrows_), ncols_(ncols_) {}

    /* Getters */
    inline const T&
    get(const size_t row, const size_t col) const {
        return this->mat_[sub_2_ind(row, col, this->ncols_)];
    }

    /* Setters */
    inline void
    set(const size_t row, const size_t col, const T value) {
        this->mat_[sub_2_ind(row, col, this->ncols_)] = value;
    }

    /* I/O */
    std::string to_string() const;

private:
    /* Member variables */
    std::unordered_map<size_t, T> mat_;
    size_t nrows_;
    size_t ncols_;
}; // class Matrix

/* IMPLEMENTATION */
template<class T>
std::string
Matrix<T>::to_string() const {
    std::string result = "";
    size_t row;
    size_t col;
    for (auto element : this->mat_) {
        std::tie(row, col) = ind_2_sub(element.first, this->ncols_);
        result += "(" + std::to_string(row) + ", " + std::to_string(col) + "): "
               + std::to_string(element.second) + "\n"; 
    }
    return result;
}

} // namespace Sparse

#endif // SPARSE_HPP_