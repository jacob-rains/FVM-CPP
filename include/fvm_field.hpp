#ifndef FVM_FIELD_HPP_
#define FVM_FIELD_HPP_

#include "fvm_point.hpp"

namespace FVM {

template<class T>
struct Field {
    std::string name;
    std::vector<T> value;

    // Standard constructor
    Field(const std::string name, const std::vector<T>& value) 
    : name(name), value(value) {}
};

typedef Field<fp_t> ScalarField;
typedef Field<Point> VectorField;

}

#endif // FVM_FIELD_HPP_