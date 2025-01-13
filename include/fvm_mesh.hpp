#ifndef FVM_MESH_HPP_
#define FVM_MESH_HPP_

#include "fvm_element.hpp"

namespace FVM {

struct Mesh {
    // Member variables
    const std::size_t idx;
    std::vector<Element*> elements;

    // Constructors
    Mesh() : idx(0), elements(0) {}
    Mesh(const std::size_t idx, const std::vector<Element*>& elements)
    : idx(idx), elements(elements) {}

    // I/O
    std::string to_string() const;
};

}

extern std::ostream& operator<<(std::ostream& stream, const FVM::Mesh e);

#endif // FVM_MESH_HPP_