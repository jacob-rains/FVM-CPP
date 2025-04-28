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
    FVM_INLINE idx_t num_values() { return this->values_.size(); }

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
        this->values());
    // Add face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = 
            this->values_[face_i] + other.values_[face_i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator-(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " - " + other.name_ + ")",
        this->values());
    // Subtract face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = 
            this->values_[face_i] - other.values_[face_i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator*(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " * " + other.name_ + ")",
        this->values());
    // Multiply face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = 
            this->values_[face_i] * other.values_[face_i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator/(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " / " + other.name_ + ")",
        this->values());
    // Divide face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = 
            this->values_[face_i] / other.values_[face_i];
    }
    return result;
}

// Field-Scalar operator overloads
template<class T>
Field<T> 
Field<T>::operator+(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " + " + std::to_string(other) + ")",
        this->values());
    // Add face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = this->values_[face_i] + other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator-(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " - " + std::to_string(other) + ")",
        this->values());
    // Subtract face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = this->values_[face_i] - other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator*(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " * " + std::to_string(other) + ")",
        this->values());
    // Multiply face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = this->values_[face_i] * other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator/(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " / " + std::to_string(other) + ")",
        this->values());
    // Divide face fields
    for (idx_t face_i = 0; face_i < this->values(); face_i++) {
        result.values_[face_i] = this->values_[face_i] / other;
    }
    return result;
}

} // namespace FVM

// Right-hand operator overloads
template<class T>
FVM_INLINE FVM::Field<T>
operator+(const FVM::fp_t other, const FVM::Field<T>& field) {
    return field + other;
}

template<class T>
FVM::Field<T>
operator-(const FVM::fp_t other, const FVM::Field<T>& field) {
    FVM::Field<T> result(
        "(" + std::to_string(other) + " - " + field.name() + ")",
        field.values());
    // Subtract face fields
    for (FVM::idx_t face_i = 0; face_i < field.values(); face_i++) {
        result.values()[face_i] = other - field.values()[face_i];
    }
    return result;
}

template<class T>
FVM_INLINE FVM::Field<T>
operator*(const FVM::fp_t other, const FVM::Field<T>& field) {
    return field * other;
}

template<class T>
FVM::Field<T>
operator/(const FVM::fp_t other, const FVM::Field<T>& field) {
    FVM::Field<T> result(
        "(" + std::to_string(other) + " / " + field.name() + ")",
        field.values());
    // Divide face fields
    for (FVM::idx_t face_i = 0; face_i < field.values(); face_i++) {
        result.values()[face_i] = other / field.values()[face_i];
    }
    return result;
}

#endif // FVM_FIELD_HPP_