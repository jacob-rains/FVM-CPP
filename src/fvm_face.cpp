// fvm_face.cpp: Source file implementing methods relevant to finite volume 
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
#include "fvm_mesh.hpp"

#if defined(DEBUG) || defined(FACE_DEBUG)
    #define DMSG(...) std::cout << __VA_ARGS__ << std::endl;
#else
    #define DMSG(...)
#endif // DEBUG || FACE_DEBUG

using namespace FVM;

// I/O
std::string 
Face::to_string() const {
    std::string result = "Face " + std::to_string(this->idx_) + ": {\n" + INDENT;
    for (idx_t point_i = 0; point_i < this->size() - 1; point_i++) {
        result += std::to_string(this->points_[point_i]) + ", ";
    }
    return result + std::to_string(this->points_[this->size() - 1]) + "\n}";
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Face f) {
    stream << f.to_string();
    return stream;
}

// Getters
const Point& 
Face::get(const idx_t id) const {
    return this->mesh_->points()[this->points_[id]];
}

const Point&
Face::centroid() const { 
    return this->centroid_; 
}

Point
Face::Sf() const { 
    return this->centroid_ * this->area_; 
}

fp_t
Face::area() const { 
    return this->area_; 
}

// Setters
void 
Face::set_mesh(Mesh* msh) {
    this->mesh_ = msh; 
}

// Static helper functions
static fp_t
triangle_area_(const Point& p1, const Point& p2, const Point& p3) {
    return 0.5 * norm(cross(p2 - p1, p3 - p1));
}

static Point
triangle_centroid_(const Point& p1, const Point& p2, const Point& p3) {
    return (p1 + p2 + p3) / 3.0;
}

static Point
compute_center_(const Face& f) {
    Point result(0, 0, 0);
    for (idx_t point_i = 0; point_i < f.size(); point_i++) {
        // Less efficient, more stable
        result += f.get(point_i) / f.size();
    }
    return result;
}

template<class T>
static bool
vectors_equal(const std::vector<T>& v1, const std::vector<T>& v2) {
    if (v1.size() != v2.size()) {
        return false;
    }
    for (size_t i = 0; i < v1.size(); i++) {
        if (v1[i] != v2[i]) {
            return false;
        }
    }
    return true;
}

// Operator overloads
bool
Face::operator==(const Face& other) const {
    return vectors_equal(this->points_, other.points_);
}

// Private method definitions
void 
Face::compute_centroid_and_surface_area_() {
    this->centroid_ = Point(0, 0, 0);
    this->area_ = 0;
    fp_t tmp_area;

    Point center = compute_center_(*this);

    for (idx_t point_i = 0; point_i < this->size() - 1; point_i++) {
        tmp_area = triangle_area_(
            center, this->get(point_i), this->get(point_i + 1)
        );
        this->area_ += tmp_area;
        this->centroid_ += tmp_area * triangle_centroid_(
            center, this->get(point_i), this->get(point_i + 1)
        );
    }
    tmp_area = triangle_area_(
        center, this->get(this->size() - 1), this->get(0)
    );
    this->area_ += tmp_area;
    this->centroid_ += tmp_area * triangle_centroid_(
        center, this->get(this->size() - 1), this->get(0)
    );
    this->centroid_ /= this->area_;
}


void
Face::process_owners_neighbors_() {
    this->owner_ = this->mesh_->owner_ids()[this->idx_];
    if (this->idx_ < this->mesh_->neighbor_ids().size()) {
        this->neighbor_ = this->mesh_->neighbor_ids()[this->idx_];
    }
}
