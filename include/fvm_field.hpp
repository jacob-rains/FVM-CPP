#ifndef FVM_FIELD_HPP_
#define FVM_FIELD_HPP_

#include "fvm_point.hpp"

namespace FVM {

template<class T>
struct Field {
    std::string name;
    T value;

    Field(const std::string name, const T value) : name(name), value(value) {}
};

typedef Field<double> ScalarField;
typedef Field<Point> VectorField;

}

#endif // FVM_FIELD_HPP_