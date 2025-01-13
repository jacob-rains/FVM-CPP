#ifndef FVM_FACE_HPP_
#define FVM_FACE_HPP_

#include "fvm_point.hpp"

namespace FVM {

struct Face {
    // Member variables
    const std::size_t idx;
    std::vector<Point*> points;
    // Indices of owner and neighbor elements
    std::ptrdiff_t owner;
    std::ptrdiff_t neighbor;

    // Constructors
    Face() : idx(0), points(0), owner(-1), neighbor(-1) {}
    Face(const std::size_t idx, const std::vector<Point*>& points)
    : idx(idx), points(points), owner(-1), neighbor(-1) 
    { this->process(); }

    // I/O
    std::string to_string() const;

    // Getters
    const Point& centroid() const;
    Point Sf() const;
    double area() const;

    // Processing
    void
    process() { this->compute_centroid_and_surface_area_(); }

private:
    // Private member variables
    Point centroid_ = Point(0, 0, 0);
    double area_ = 0;

    void compute_centroid_and_surface_area_();
};

}

extern std::ostream& operator<<(std::ostream& stream, const FVM::Face p);

#endif // FVM_FACE_HPP_