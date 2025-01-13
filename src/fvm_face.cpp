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
    std::string result = "Face " + std::to_string(this->idx_) + ": {\n";
    for (idx_t point_i = 0; point_i < this->size(); point_i++) {
        DMSG(result)
        result += INDENT + this->get(point_i).to_string() + "\n";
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

double
Face::area() const { 
    return this->area_; 
}

// Setters
void 
Face::set_mesh(Mesh* msh) {
    DMSG("In set_mesh: ");
    DMSG("Queried by " << std::hex << msh);
    this->mesh_ = msh; 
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
    for (idx_t point_i = 0; point_i < f.size(); point_i++) {
        // Less efficient, more stable
        result += f.get(point_i) / f.size();
    }
    return result;
}

// Private method definitions
void 
Face::compute_centroid_and_surface_area_() {
    double tmp_area;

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