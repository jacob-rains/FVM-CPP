#include "fvm_point.hpp"

#if defined(DEBUG) || defined(POINT_DEBUG)
#define DMSG(...) std::cout << __VA_ARGS__ << std::endl;
#else
#define DMSG(...)
#endif // DEBUG || POINT_DEBUG

using namespace FVM;

// I/O
std::string 
Point::to_string() const {
    return "<" + std::to_string(this->x) + ", "
               + std::to_string(this->y) + ", "
               + std::to_string(this->z) + ">";
}

// Operator overloads
Point
Point::operator-() const {
    return Point(
        -this->x,
        -this->y,
        -this->z
    );
}

Point
Point::operator+(const Point other) const {
    return Point(
        this->x + other.x,
        this->y + other.y,
        this->z + other.z
    );
}

Point
Point::operator-(const Point other) const {
    return Point(
        this->x - other.x,
        this->y - other.y,
        this->z - other.z
    );
}

Point
Point::operator+(const double other) const {
    return Point(
        this->x + other,
        this->y + other,
        this->z + other
    );
}

Point
Point::operator-(const double other) const {
    return Point(
        this->x - other,
        this->y - other,
        this->z - other
    );
}

Point
Point::operator*(const double other) const {
    return Point(
        this->x * other,
        this->y * other,
        this->z * other
    );
}

Point
Point::operator/(const double other) const {
    return Point(
        this->x / other,
        this->y / other,
        this->z / other
    );
}

Point
operator+(const double other, const Point p) {
    return p + other;
}

Point
operator*(const double other, const Point p) {
    return p * other;
}

Point
operator-(const double other, const Point p) {
    return Point(
        other - p.x,
        other - p.y,
        other - p.z
    );
}

Point
operator/(const double other, const Point p) {
    return Point(
        other / p.x,
        other / p.y,
        other / p.z
    );
}

std::ostream&
operator<<(std::ostream& stream, const FVM::Point p) {
    stream << p.to_string();
    return stream;
}

// Operator assignment overloads
Point&
Point::operator+=(const Point other) {
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return *this;
}

Point&
Point::operator-=(const Point other) {
    this->x -= other.x;
    this->y -= other.y;
    this->z -= other.z;
    return *this;
}

Point&
Point::operator+=(const double other) {
    this->x += other;
    this->y += other;
    this->z += other;
    return *this;
}

Point&
Point::operator-=(const double other) {
    this->x -= other;
    this->y -= other;
    this->z -= other;
    return *this;
}

Point&
Point::operator*=(const double other) {
    this->x *= other;
    this->y *= other;
    this->z *= other;
    return *this;
}

Point&
Point::operator/=(const double other) {
    this->x /= other;
    this->y /= other;
    this->z /= other;
    return *this;
}

// Extrema
double 
Point::max() const {
    return std::max(std::max(this->x, this->y), this->z);
}

double 
Point::min() const {
    return std::min(std::min(this->x, this->y), this->z);
};

// Vector operations for Points
double
dot(const Point p1, const Point p2) {
    return (
        p1.x * p2.x
        + p1.y * p2.y
        + p1.z * p2.z
    );
}

Point
cross(const Point p1, const Point p2) {
    return Point(
        p1.y * p2.z - p1.z * p2.y,
        p1.z * p2.x - p1.x * p2.z,
        p1.x * p2.y - p1.y * p2.x
    );
}

double
norm(const Point p) {
    return std::sqrt(norm2(p));
}

double
norm2(const Point p) {
    const double p_max = p.max();
    return sqr(p_max) * (
        sqr(p.x / p_max)
        + sqr(p.y / p_max)
        + sqr(p.z / p_max)
    );
}

// Checks if the 1-norm of the difference is small
bool
is_close(const Point p1, const Point p2) {
    return (
        is_close(p1.x, p2.x)
        && is_close(p1.y, p2.y)
        && is_close(p1.z, p2.z)
    );
}