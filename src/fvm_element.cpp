// fvm_element.cpp: Source file implementing methods relevant to finite volume 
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
#include "fvm_mesh.hpp"

#if defined(DEBUG) || defined(ELEMENT_DEBUG)
    #define DMSG(...) std::cout << __VA_ARGS__ << std::endl;
#else
    #define DMSG(...)
#endif // DEBUG || ELEMENT_DEBUG

using namespace FVM;

// I/O
std::string 
Element::to_string() const {
    std::string result = "Element " + std::to_string(this->idx_) + ": {\n";
    for (idx_t face_i = 0; face_i < this->size(); face_i++) {
        result += INDENT 
               + "Face " + std::to_string(this->faces_[face_i]) + "\n";
    }
    return result + "}";
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Element e) {
    stream << e.to_string();
    return stream;
}

// Getters
const Face& 
Element::get(const idx_t id) const {
    return this->mesh_->faces()[this->faces_[id]];
}

const Point& 
Element::get_point(const idx_t id) const {
    return this->mesh_->points()[this->points_[id]];
}

// Setters
void 
Element::add_face(const idx_t id) { 
    this->faces_.push_back(id);
    this->face_signs_.push_back(-1);
}

// Operator overloads
bool
Element::operator==(const Element& other) const {
    if (this->idx_ != other.idx_) {
        return false;
    }
    for (idx_t face_i = 0; face_i < this->size(); face_i++) {
        if (this->faces_[face_i] != other.faces_[face_i]) {
            return false;
        }
    }
    return true;
}

// Static helper functions
static Point
compute_element_center_(const Element& e) {
    Point result(0, 0, 0);
    for (idx_t point_i = 0; point_i < e.point_ids().size(); point_i++) {
        // Less efficient, more stable
        result += e.get_point(point_i) / e.point_ids().size();
    }
    return result;
}

static FVM_INLINE fp_t
compute_pyramid_volume_(const Point& p, const Face& f) {
    return dot(f.centroid() - p, f.Sf()) / 3;
}

static Point
compute_pyramid_center_(const Point& p, const Face& f) {
    Point result(0, 0, 0);
    for (idx_t point_i = 0; point_i < f.size(); point_i++) {
        result += f[point_i] / (f.size() + 1);
    }
    return result + p / (f.size() + 1);
}

static FVM_INLINE Point
compute_pyramid_centroid_(const Point& p, const Face& f) {
    const Point center = compute_pyramid_center_(p, f);
    return 0.75 * f.centroid() + 0.25 * center;
}

// Private method definitions
void
Element::compute_centroid_and_volume_() {
    this->centroid_ = Point(0, 0, 0);
    this->volume_ = 0;
    fp_t tmp_vol;
    Point tmp_centroid;

    Point center = compute_element_center_(*this);
    for (idx_t face_i = 0; face_i < this->size(); face_i++) {
        tmp_vol = compute_pyramid_volume_(center, this->get(face_i));
        this->centroid_ += 
            tmp_vol * compute_pyramid_centroid_(center, this->get(face_i));
        this->volume_ += tmp_vol;
    }
    this->centroid_ /= this->volume_;
}

void
Element::collect_points_and_assign_face_signs_() {
    for (idx_t face_i = 0; face_i < this->size(); face_i++) {
        // If the face is owned by this element, set its sign to +1
        if (this->idx_ == this->get(face_i).owner_id()) {
            this->face_signs_[face_i] = 1;
        }
        for (idx_t point_i = 0; point_i < this->get(face_i).size(); point_i++) {
            if (contains(this->points_, this->get(face_i).point_ids()[point_i])) {
                this->points_.push_back(this->get(face_i).point_ids()[point_i]);
            }
        }
    }
}
