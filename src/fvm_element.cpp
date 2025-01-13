#include "fvm_element.hpp"
#include "fvm_basic.hpp"

using namespace FVM;

// I/O
std::string 
Element::to_string() const {
    std::string result = "Element " + std::to_string(this->idx) + ": {\n";
    for (size_t face_i = 0; face_i < this->faces.size(); face_i++) {
        result += INDENT 
               + "Face " + std::to_string(this->faces[face_i]->idx) + "\n";
    }
    return result + "}";
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Element e) {
    stream << e.to_string();
    return stream;
}

// Static helper functions
static Point
compute_element_center_(const Element& e) {
    Point result(0, 0, 0);
    for (size_t point_i = 0; point_i < e.points().size(); point_i++) {
        // Less efficient, more stable
        result += *(e.points()[point_i]) / e.points().size();
    }
    return result;
}

static inline double
compute_pyramid_volume_(const Point& p, const Face& f) {
    return dot(f.centroid() - p, f.Sf()) / 3;
}

static Point
compute_pyramid_center_(const Point& p, const Face& f) {
    Point result(0, 0, 0);
    for (size_t point_i = 0; point_i < f.points.size(); point_i++) {
        result += *(f.points[point_i]) / (f.points.size() + 1);
    }
    return result + p / (f.points.size() + 1);
}

static inline Point
compute_pyramid_centroid_(const Point& p, const Face& f) {
    const Point center = compute_pyramid_center_(p, f);
    return 0.75 * f.centroid() + 0.25 * center;
}

// Private method definitions
void
Element::compute_centroid_and_volume_() {
    double tmp_vol;
    Point tmp_centroid;

    Point center = compute_element_center_(*this);
    for (size_t face_i = 0; face_i < this->faces.size(); face_i++) {
        tmp_vol = compute_pyramid_volume_(center, *(this->faces[face_i]));
        this->centroid_ += 
            tmp_vol * compute_pyramid_centroid_(center, *(this->faces[face_i]));
        this->volume += tmp_vol;
    }
    this->centroid_ /= this->volume;
}

void
Element::collect_points_() {
    for (size_t face_i = 0; face_i < this->faces.size(); face_i++) {
        for (size_t point_i = 0; point_i < this->faces[face_i]->points.size(); point_i++) {
            if (contains(this->points_, this->faces[face_i]->points[point_i])) {
                this->points_.push_back(this->faces[face_i]->points[point_i]);
            }
        }
    }
}