#ifndef FVM_ELEMENT_HPP_
#define FVM_ELEMENT_HPP_

#include "fvm_face.hpp"

namespace FVM {

struct Element {
    // Member variables
    const std::size_t idx;
    std::vector<Face*> faces;
    Point centroid;

    // Constructors
    Element() : idx(0), faces(0) {}
    Element(const std::size_t idx, const std::vector<Face*>& faces)
    : idx(idx), faces(faces) {}

    // I/O
    std::string to_string() const;

    // Getters
    inline const std::vector<Point*>&
    points() const { return this->points_; }

    // Processing
    void 
    process() { this->collect_points_(); this->compute_centroid_and_volume_(); }

private:
    // Private member variables
    std::vector<Point*> points_;
    Point centroid_ = Point(0, 0, 0);
    double volume = 0;

    void collect_points_();
    void compute_centroid_and_volume_();
};

}

extern std::ostream& operator<<(std::ostream& stream, const FVM::Element e);

#endif // FVM_ELEMENT_HPP_