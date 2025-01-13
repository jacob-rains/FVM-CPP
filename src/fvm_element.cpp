#include "fvm_element.hpp"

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
    DMSG("Querying element " + std::to_string(this->idx_) 
         + " for face " + std::to_string(id));
    return this->mesh_->faces()[this->faces_[id]];
}

const Point& 
Element::get_point(const idx_t id) const {
    return this->mesh_->points()[this->points_[id]];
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

static FVM_INLINE double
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
    double tmp_vol;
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
Element::collect_points_() {
    for (idx_t face_i = 0; face_i < this->size(); face_i++) {
        for (idx_t point_i = 0; point_i < this->get(face_i).size(); point_i++) {
            if (contains(this->points_, this->get(face_i).point_ids()[point_i])) {
                this->points_.push_back(this->get(face_i).point_ids()[point_i]);
            }
        }
    }
}