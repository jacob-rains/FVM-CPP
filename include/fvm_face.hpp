// fvm_face.hpp: Header file defining methods relevant to finite volume 
// faces.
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
#ifndef FVM_FACE_HPP_
#define FVM_FACE_HPP_

#include "fvm_point.hpp"

namespace FVM {

// Forward declaration of Mesh
class Mesh;

class Face {
public:
    /* Constructors */
    // Default
    Face() : mesh_(0), idx_(0), points_(0), owner_(0), neighbor_(-1) {}
    // Standard
    Face(const idx_t id, const std::vector<idx_t> pts)
    : mesh_(0), idx_(id), points_(pts), owner_(0), neighbor_(-1) {}

    /* I/O */
    std::string to_string() const;

    /* Getters */
    // Get Point by local index
    const Point& get(const idx_t id) const;
    // Get global index of face
    FVM_INLINE idx_t idx() const { return this->idx_; }
    // Get list of global indices that define face
    FVM_INLINE const std::vector<idx_t>&
    point_ids() const { return this->points_; }
    // Get size of face (number of points)
    FVM_INLINE idx_t size() const { return this->points_.size(); }
    // Get centroid of face (must be processed first)
    const Point& centroid() const;
    // Get surface area vector of face (must be processed first)
    Point Sf() const;
    // Get area of face (must be processed first)
    fp_t area() const;
    // Get geometric diffusion coefficient
    FVM_INLINE fp_t
    geometric_diffusion() const { return this->geometric_diffusion_; }
    // Get face weighting factor
    FVM_INLINE fp_t face_weight() const { return this->face_weight_; }
    // Get owner id
    FVM_INLINE idx_t owner_id() const { return this->owner_; }
    // Get neighbor id
    FVM_INLINE sidx_t neighbor_id() const { return this->neighbor_; }
    // Check if face is a boundary face
    FVM_INLINE bool is_boundary() const { return this->neighbor_ == -1; }

    /* Setters */
    // Set pointer to parent mesh
    void set_mesh(Mesh* msh);
    // Set index
    void set_idx(const idx_t id) { this->idx_ = id; }
    // Set owner index
    void set_owner(const idx_t id) { this->owner_ = id; }
    // Set neighbor index
    void set_neighbor(const sidx_t id) { this->neighbor_ = id; }

    /* Operator overloads */
    // Get Point by local index.  Alias of get().
    FVM_INLINE const Point&
    operator[](const idx_t id) const { return this->get(id); }
    // Equality overloads
    bool operator==(const Face& other) const;
    FVM_INLINE bool
    operator!=(const Face& other) const { return !(*this == other); }

    /* Processor */
    // Process face by computing centroid and surface area
    void process() { this->process_owners_neighbors_();
                     this->compute_centroid_and_surface_area_(); }

private:
    /* Member variables */
    // Pointer to parent mesh, set by set_mesh()
    Mesh* mesh_;
    // Index of self in parent mesh's list of faces
    idx_t idx_;
    // List of indices that reference which points define the face
    std::vector<idx_t> points_;
    // Index of owner element
    idx_t owner_;
    // Index of neighbor element (-1 if a boundary face)
    sidx_t neighbor_;

    /* Member variables not normally initialized by constructor */
    // Centroid of face, computed in compute_centroid_and_surface_area_()
    Point centroid_;
    // Area of face, computed in compute_centroid_and_surface_area_()
    fp_t area_;
    /* TODO: Set these */
    // Geometric diffusion coefficient
    fp_t geometric_diffusion_ = 0;
    // Face weighting factor (contribution of owner element)
    fp_t face_weight_ = 0;
    
    /* Private processors */
    void compute_centroid_and_surface_area_();
    void process_owners_neighbors_();

    /* TODO: Implement these */
    // Compute geometric diffusion coefficient 
    // (must have owner_ and neighbor_ assigned)
    void compute_geometric_diffusion_();
    // Compute face weighting factor (must have owner_ and neighbor_ assigned)
    void compute_face_weight_();
}; // class Face

} // namespace FVM

extern std::ostream& operator<<(std::ostream& stream, const FVM::Face p);

#endif // FVM_FACE_HPP_
