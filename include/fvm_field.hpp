#ifndef FVM_FIELD_HPP_
#define FVM_FIELD_HPP_

#include "fvm_point.hpp"

namespace FVM {

template<class T>
struct Field {
public:
    // Standard constructor
    Field(const std::string name, const idx_t num_values) 
    : name_(name), values_(num_values, 0) {}
    // Constructor for copying a field by its values
    Field(const std::string name, const std::vector<T>& values) 
    : name_(name), values_(values) {}

    // Getters
    FVM_INLINE std::string& name() { return this->name_; }
    // Get field values at the mesh faces
    FVM_INLINE std::vector<T>& values() { return this->values_; }
    FVM_INLINE idx_t size() { return this->values_.size(); }

    // Operator overloads
    Field operator+(const Field& other) const;
    Field operator-(const Field& other) const;
    Field operator*(const Field& other) const;
    Field operator/(const Field& other) const;
    Field operator+(const fp_t other) const;
    Field operator-(const fp_t other) const;
    Field operator*(const fp_t other) const;
    Field operator/(const fp_t other) const;

private:
    std::string name_;
    std::vector<T> values_;
};

// Typedefs
typedef Field<fp_t> ScalarField;
typedef Field<Point> VectorField;

// Field-Field operator overloads
template<class T>
Field<T> 
Field<T>::operator+(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " + " + other.name_ + ")",
        this->size()
    );
    // Add fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] + other.values_[i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator-(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " - " + other.name_ + ")",
        this->size()
    );
    // Subtract fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] - other.values_[i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator*(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " * " + other.name_ + ")",
        this->size()
    );
    // Multiply fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] * other.values_[i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator/(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " / " + other.name_ + ")",
        this->size()
    );
    // Divide fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] / other.values_[i];
    }
    return result;
}

// Field-Scalar operator overloads
template<class T>
Field<T> 
Field<T>::operator+(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " + " + std::to_string(other) + ")",
        this->size()
    );
    // Add fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] + other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator-(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " - " + std::to_string(other) + ")",
        this->size()
    );
    // Subtract fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] - other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator*(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " * " + std::to_string(other) + ")",
        this->size()
    );
    // Multiply fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] * other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator/(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " / " + std::to_string(other) + ")",
        this->size()
    );
    // Divide fields
    for (idx_t i = 0; i < this->size(); i++) {
        result.values_[i] = this->values_[i] / other;
    }
    return result;
}

} // namespace FVM

#endif // FVM_FIELD_HPP_