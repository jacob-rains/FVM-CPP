#ifndef FVM_FIELD_HPP_
#define FVM_FIELD_HPP_

#include "fvm_point.hpp"

namespace FVM {

template<class T>
struct Field {
public:
    // Standard constructor
    Field(const std::string name, const idx_t num_faces, const idx_t num_elements) 
    : name_(name), face_values_(num_faces, 0), element_values_(num_elements, 0) {}
    // Constructor for copying data, but not the name
    Field(const std::string name, const std::vector<T>& face_values, const std::vector<T>& element_values) 
    : name_(name), face_values_(face_values), element_values_(element_values) {}

    // Getters
    FVM_INLINE std::string& name() { return this->name_; }
    // Get field values at the mesh faces
    FVM_INLINE std::vector<T>& face_values() { return this->face_values_; }
    // Get field values at the mesh element centroids
    FVM_INLINE std::vector<T>& element_values() { return this->element_values_; }

private:
    std::string name_;
    std::vector<T> face_values_;
    std::vector<T> element_values_;
};

typedef Field<fp_t> ScalarField;
typedef Field<Point> VectorField;

}

#endif // FVM_FIELD_HPP_