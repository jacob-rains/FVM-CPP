// fvm_element.hpp: Header file defining methods relevant to finite volume 
// elements.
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
#ifndef FVM_ELEMENT_HPP_
#define FVM_ELEMENT_HPP_

#include "fvm_face.hpp"

namespace FVM {

class Element {
public:
    /* Constructors */
    // Default
    Element() : mesh_(0), idx_(0), faces_(0) {}
    // Standard
    Element(const idx_t id, const std::vector<idx_t> fcs)
    : mesh_(0), idx_(id), faces_(fcs), face_signs_(fcs.size(), -1) {}

    /* I/O */
    std::string to_string() const;

    /* Getters */
    // Get Face by local index
    const Face& get(const idx_t id) const;
    // Get Point by local index (not in any particular order)
    const Point& get_point(const idx_t id) const;
    // Get global index of element
    FVM_INLINE idx_t idx() const { return this->idx_; }
    // Get list of global indices of faces in element
    FVM_INLINE const std::vector<idx_t>&
    face_ids() const { return this->faces_; }
    // Get list of global indices of points in element
    FVM_INLINE const std::vector<idx_t>&
    point_ids() const { return this->points_; }
    // Get size of element (number of faces)
    FVM_INLINE idx_t size() const { return this->faces_.size(); }
    // Get vector of face signs
    FVM_INLINE const std::vector<int>&
    face_signs() const { return this->face_signs_; }

    /* Setters */
    // Set pointer to parent mesh
    void set_mesh(Mesh* msh) { this->mesh_ = msh; }
    // Set index
    void set_idx(const idx_t id) { this->idx_ = id; }
    // Append face to element's face list
    void add_face(const idx_t id);

    /* Operator overloads */
    // Get Face by local index.  Alias of get().
    FVM_INLINE const Face&
    operator[](const idx_t id) const { return this->get(id); }
    // Equality overloads
    bool operator==(const Element& other) const;
    FVM_INLINE bool
    operator!=(const Element& other) const { return !(*this == other); }

    /* Processor */
    // Process element by collecting all defining points, and then
    // computing centroid and volume
    void 
    process() { this->collect_points_and_assign_face_signs_(); 
                this->compute_centroid_and_volume_(); }

private:
    /* Member variables */
    // Pointer to parent mesh, set by set_mesh()
    Mesh* mesh_;
    // Index of self in parent mesh's list of elements
    idx_t idx_;
    // List of indices that reference which faces define the element
    std::vector<idx_t> faces_;
    // Signs of each face.  1 if owner, -1 if neighbor
    std::vector<int> face_signs_;

    /* Member variables not normally initialized by constructor */
    // List of indices that reference which unique points define the element.
    // Computed by collect_points_()
    std::vector<idx_t> points_;
    // Centroid of element, computed in compute_centroid_and_volume_()
    Point centroid_;
    // Volume of element, computed in compute_centroid_and_volume_()
    fp_t volume_;

    /* Private processors */
    // Collect all points that define element without duplicates.
    void collect_points_and_assign_face_signs_();
    // Compute centroid and volume of element
    void compute_centroid_and_volume_();
}; // class Element

} // namespace FVM

extern std::ostream& operator<<(std::ostream& stream, const FVM::Element e);

#endif // FVM_ELEMENT_HPP_
