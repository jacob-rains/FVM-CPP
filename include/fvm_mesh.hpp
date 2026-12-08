// fvm_element.hpp: Header file defining methods relevant to finite volume 
// meshes.
//
// Copyright (C) 2026  Jacob Rains
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published
// by the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.
#ifndef FVM_MESH_HPP_
#define FVM_MESH_HPP_

#include "fvm_element.hpp"
#include "fvm_field.hpp"

namespace FVM {

class Mesh {
public:
    /* Constructors */
    // Default
    Mesh() : idx_(0), points_(0), faces_(0), elements_(0) {}
    // Standard
    Mesh(const idx_t idx, const std::vector<Point>& pts,
         const std::vector<Face>& fcs, const std::vector<Element>& elems,
         const std::vector<idx_t>& owner_ids, 
         const std::vector<idx_t>& neighbor_ids) 
    : idx_(idx), points_(pts), 
      faces_(fcs), elements_(elems), owner_ids_(owner_ids), 
      neighbor_ids_(neighbor_ids) { this->process(); }

    /* I/O */
    std::string to_string() const;

    /* Getters */
    // Get global index of mesh
    FVM_INLINE idx_t idx() const { return this->idx_; }
    FVM_INLINE idx_t num_points() const { return this->points_.size(); }
    FVM_INLINE idx_t num_faces() const { return this->faces_.size(); }
    FVM_INLINE idx_t num_elements() const { return this->elements_.size(); }
    // Get array of points
    FVM_INLINE const std::vector<Point>&
    points() const { return this->points_; }
    // Get array of faces
    FVM_INLINE const std::vector<Face>&
    faces() const { return this->faces_; }
    // Get array of elements
    FVM_INLINE const std::vector<Element>&
    elements() const { return this->elements_; }
    // Get array of elements
    FVM_INLINE const std::vector<idx_t>&
    owner_ids() const { return this->owner_ids_; }
    // Get array of elements
    FVM_INLINE const std::vector<idx_t>&
    neighbor_ids() const { return this->neighbor_ids_; }
    // Access mesh fields
    FVM_INLINE std::vector<ScalarField>&
    get_scalar_fields() { return this->scalar_fields_; }
    FVM_INLINE std::vector<VectorField>&
    get_vector_fields() { return this->vector_fields_; }

    /* Setters */
    // Set array of points
    void set_points(const std::vector<Point>& points);
    // Set array of faces
    void set_faces(const std::vector<Face>& faces);
    // Set array of elements
    void set_elements(const std::vector<Element>& elements);
    // Set array of owners
    void set_owner_ids(const std::vector<idx_t>& owner_ids);
    // Set array of neighbors
    void set_neighbor_ids(const std::vector<idx_t>& neighbor_ids);

    /* Operator overloads */
    // Equality overloads
    bool operator==(const Mesh& other) const;
    FVM_INLINE bool
    operator!=(const Mesh& other) const { return !(*this == other); }

    /* Processor */
    // Process mesh by processing each face followed by processing each element
    void process() { this->process_faces_(); this->process_elements_(); };

private:
    /* Member variables */
    // Index of self in case multiple meshes are implemented in the future
    idx_t idx_;
    // Array of points that define the mesh
    std::vector<Point> points_;
    // Array of faces that define the mesh
    std::vector<Face> faces_;
    // Array of elements that define the mesh
    std::vector<Element> elements_;
    // Array of indices for owners and neighbors (just in case for now)
    std::vector<idx_t> owner_ids_;
    std::vector<idx_t> neighbor_ids_;
    // Mesh fields
    std::vector<ScalarField> scalar_fields_;
    std::vector<VectorField> vector_fields_;
    

    /* Private processors */
    // Processes each child face
    void process_faces_();
    // Processes each child element
    void process_elements_();
}; // class Mesh

} // namespace FVM

extern std::ostream& operator<<(std::ostream& stream, const FVM::Mesh e);

#endif // FVM_MESH_HPP_
