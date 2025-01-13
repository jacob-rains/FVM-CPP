#include "fvm_face.hpp"
#include "fvm_basic.hpp"

using namespace FVM;

// I/O
std::string 
Face::to_string() const {
    std::string result = "Face " + std::to_string(this->idx) + ": {\n";
    for (size_t point_i = 0; point_i < this->points.size(); point_i++) {
        result += INDENT + this->points[point_i]->to_string() + "\n";
    }
    return result + "}";
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Face f) {
    stream << f.to_string();
    return stream;
}

// Getters
const Point&
Face::centroid() const { 
    return this->centroid_; 
}

Point
Face::Sf() const { 
    return this->centroid_ * this->area_; 
}

double
Face::area() const { 
    return this->area_; 
}

// Static helper functions
static double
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
    for (size_t point_i = 0; point_i < f.points.size(); point_i++) {
        // Less efficient, more stable
        result += *(f.points[point_i]) / f.points.size();
    }
    return result;
}

// Private method definitions
void 
Face::compute_centroid_and_surface_area_() {
    double tmp_area;

    Point center = compute_center_(*this);

    for (size_t point_i = 0; point_i < this->points.size() - 1; point_i++) {
        tmp_area = triangle_area_(
            center, *(this->points[point_i]), *(this->points[point_i + 1])
        );
        this->area_ += tmp_area;
        this->centroid_ += tmp_area * triangle_centroid_(
            center, *(this->points[point_i]), *(this->points[point_i + 1])
        );
    }
    tmp_area = triangle_area_(
        center, *(this->points[this->points.size() - 1]), *(this->points[0])
    );
    this->area_ += tmp_area;
    this->centroid_ += tmp_area * triangle_centroid_(
        center, *(this->points[this->points.size() - 1]), *(this->points[0])
    );
    this->centroid_ /= this->area_;
}