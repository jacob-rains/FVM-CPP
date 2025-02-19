#ifndef FVM_FIELD_HPP_
#define FVM_FIELD_HPP_

#include "fvm_point.hpp"

namespace FVM {

template<class T>
struct Field {
public:
    // Standard constructor
    Field(const std::string name,
          const idx_t num_face_values, 
          const idx_t num_element_values) 
    : name_(name),
      face_values_(num_face_values, 0),
      element_values_(num_element_values, 0) {}
    // Constructor for copying a field by its values
    Field(const std::string name,
          const std::vector<T>& face_values, 
          const std::vector<T>& element_values) 
    : name_(name),
      face_values_(face_values), 
      element_values_(element_values) {}

    // Getters
    FVM_INLINE std::string& name() { return this->name_; }
    // Get field values at the mesh faces
    FVM_INLINE std::vector<T>& face_values() { return this->face_values_; }
    FVM_INLINE std::vector<T>& element_values() { return this->element_values_; }
    FVM_INLINE idx_t num_face_values() { return this->face_values_.size(); }
    FVM_INLINE idx_t num_element_values() { return this->element_values_.size(); }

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
    std::vector<T> face_values_;
    std::vector<T> element_values_;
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
        this->num_face_values(),
        this->num_element_values()
    );
    // Add face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = 
            this->face_values_[face_i] + other.face_values_[face_i];
    }
    // Add element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = 
            this->element_values_[elem_i] + other.element_values_[elem_i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator-(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " - " + other.name_ + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Subtract face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = 
            this->face_values_[face_i] - other.face_values_[face_i];
    }
    // Subtract element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = 
            this->element_values_[elem_i] - other.element_values_[elem_i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator*(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " * " + other.name_ + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Multiply face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = 
            this->face_values_[face_i] * other.face_values_[face_i];
    }
    // Multiply element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = 
            this->element_values_[elem_i] * other.element_values_[elem_i];
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator/(const Field<T>& other) const {
    Field<T> result(
        "(" + this->name + " / " + other.name_ + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Divide face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = 
            this->face_values_[face_i] / other.face_values_[face_i];
    }
    // Divide element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = 
            this->element_values_[elem_i] / other.element_values_[elem_i];
    }
    return result;
}

// Field-Scalar operator overloads
template<class T>
Field<T> 
Field<T>::operator+(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " + " + std::to_string(other) + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Add face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = this->face_values_[face_i] + other;
    }
    // Add element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = this->element_values_[elem_i] + other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator-(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " - " + std::to_string(other) + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Subtract face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = this->face_values_[face_i] - other;
    }
    // Subtract element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = this->element_values_[elem_i] - other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator*(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " * " + std::to_string(other) + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Multiply face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = this->face_values_[face_i] * other;
    }
    // Multiply element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = this->element_values_[elem_i] * other;
    }
    return result;
}

template<class T>
Field<T> 
Field<T>::operator/(const fp_t other) const {
    Field<T> result(
        "(" + this->name + " / " + std::to_string(other) + ")",
        this->num_face_values(),
        this->num_element_values()
    );
    // Divide face fields
    for (idx_t face_i = 0; face_i < this->num_face_values(); face_i++) {
        result.face_values_[face_i] = this->face_values_[face_i] / other;
    }
    // Divide element fields
    for (idx_t elem_i = 0; elem_i < this->num_element_values(); elem_i++) {
        result.element_values_[elem_i] = this->element_values_[elem_i] / other;
    }
    return result;
}

} // namespace FVM

// Right-hand operator overloads
template<class T>
extern FVM_INLINE FVM::Field<T>
operator+(const FVM::fp_t other, const FVM::Field<T>& field) {
    return field + other;
}

template<class T>
extern FVM::Field<T>
operator-(const FVM::fp_t other, const FVM::Field<T>& field) {
    FVM::Field<T> result(
        "(" + std::to_string(other) + " - " + field.name() + ")",
        field.num_face_values(),
        field.num_element_values()
    );
    // Subtract face fields
    for (FVM::idx_t face_i = 0; face_i < field.num_face_values(); face_i++) {
        result.face_values()[face_i] = other - field.face_values()[face_i];
    }
    // Subtract element fields
    for (FVM::idx_t elem_i = 0; elem_i < field.num_element_values(); elem_i++) {
        result.element_values()[elem_i] = other - field.element_values()[elem_i];
    }
    return result;
}

template<class T>
extern FVM_INLINE FVM::Field<T>
operator*(const FVM::fp_t other, const FVM::Field<T>& field) {
    return field * other;
}

template<class T>
extern FVM::Field<T>
operator/(const FVM::fp_t other, const FVM::Field<T>& field) {
    FVM::Field<T> result(
        "(" + std::to_string(other) + " / " + field.name() + ")",
        field.num_face_values(),
        field.num_element_values()
    );
    // Divide face fields
    for (FVM::idx_t face_i = 0; face_i < field.num_face_values(); face_i++) {
        result.face_values()[face_i] = other / field.face_values()[face_i];
    }
    // Divide element fields
    for (FVM::idx_t elem_i = 0; elem_i < field.num_element_values(); elem_i++) {
        result.element_values()[elem_i] = other / field.element_values()[elem_i];
    }
    return result;
}

#endif // FVM_FIELD_HPP_