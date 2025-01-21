#include "fvm_mesh.hpp"

#if defined(DEBUG) || defined(MESH_DEBUG)
    #define DMSG(...) std::cout << __VA_ARGS__ << std::endl;
#else
    #define DMSG(...)
#endif // DEBUG || MESH_DEBUG

using namespace FVM;

// I/O
std::string 
Mesh::to_string() const {
    std::string result = "Mesh " + std::to_string(this->idx_) + ": "
                       + std::to_string(this->num_points()) + " Points, "
                       + std::to_string(this->num_faces()) + " Faces, "
                       + std::to_string(this->num_elements()) + " Elements {\n";
    for (idx_t elem_i = 0; elem_i < this->elements_.size(); elem_i++) {
        const Element* tmp_elem = &(this->elements_[elem_i]);
        result += INDENT 
               + "Element " + std::to_string(tmp_elem->idx()) + ": {\n";
        for (idx_t face_i = 0; face_i < tmp_elem->size(); face_i++) {
            result += INDENT + INDENT
                   + "Face " + std::to_string(tmp_elem->face_ids()[face_i]) + "\n";
        }
        result += INDENT + "}\n";
    }
    return result + "}";
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Mesh m) {
    stream << m.to_string();
    return stream;
}

// Setters
void
Mesh::set_points(const std::vector<Point>& points) { 
    this->points_ = points; 
}

void
Mesh::set_faces(const std::vector<Face>& faces) { 
    this->faces_ = faces; 
}

void
Mesh::set_elements(const std::vector<Element>& elements) { 
    this->elements_ = elements; 
}

void
Mesh::set_owner_ids(const std::vector<idx_t>& owner_ids) {
    this->owner_ids_ = owner_ids;
}

void
Mesh::set_neighbor_ids(const std::vector<idx_t>& neighbor_ids) {
    this->neighbor_ids_ = neighbor_ids;
}

// Operator overloads
bool
Mesh::operator==(const Mesh& other) const {
    if (this->idx_ != other.idx_) {
        return false;
    }
    for (idx_t elem_i = 0; elem_i < this->elements_.size(); elem_i++) {
        if (this->elements_[elem_i] != other.elements_[elem_i]) {
            return false;
        }
    }
    return true;
}

// Processing
void
Mesh::process_faces_() {
    for (idx_t face_i = 0; face_i < this->faces_.size(); face_i++) {
        this->faces_[face_i].set_mesh(this);
        this->faces_[face_i].process();
    }
}

void
Mesh::process_elements_() {
    for (idx_t elem_i = 0; elem_i < this->elements_.size(); elem_i++) {
        this->elements_[elem_i].set_mesh(this);
        this->elements_[elem_i].process();
    }
}