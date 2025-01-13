#include "fvm_mesh.hpp"
#include "fvm_basic.hpp"

using namespace FVM;

// I/O
std::string 
Mesh::to_string() const {
    std::string result = "Mesh " + std::to_string(this->idx) + ": {\n";
    for (size_t elem_i = 0; elem_i < this->elements.size(); elem_i++) {
        result += INDENT 
               + "Element " + std::to_string(this->elements[elem_i]->idx) + "\n";
    }
    return result + "}";
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Mesh m) {
    stream << m.to_string();
    return stream;
}