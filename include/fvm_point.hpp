#ifndef FVM_POINT_HPP_
#define FVM_POINT_HPP_

#include <iostream>
#include "fvm_basic.hpp"

namespace FVM {

struct Point {
    // Member variables
    fp_t x;
    fp_t y;
    fp_t z;

    // Constructors
    Point() : x(0), y(0), z(0) {}
    Point(const fp_t value) : x(value), y(value), z(value) {}
    Point(const fp_t x, const fp_t y, const fp_t z)
    : x(x), y(y), z(z) {}

    // I/O
    std::string to_string() const;

    // Operator overloads
    Point operator-() const;
    Point operator+(const Point other) const;
    Point operator-(const Point other) const;
    Point operator+(const fp_t other) const;
    Point operator-(const fp_t other) const;
    Point operator*(const fp_t other) const;
    Point operator/(const fp_t other) const;

    // Operator assignment overloads
    Point& operator+=(const Point other);
    Point& operator-=(const Point other);
    Point& operator+=(const fp_t other);
    Point& operator-=(const fp_t other);
    Point& operator*=(const fp_t other);
    Point& operator/=(const fp_t other);

    // Extrema
    fp_t max() const;
    fp_t min() const;
};

} // namespace FVM

// Right-hand point operator overloads
extern FVM::Point operator+(const FVM::fp_t other, const FVM::Point p);
extern FVM::Point operator*(const FVM::fp_t other, const FVM::Point p);
extern FVM::Point operator-(const FVM::fp_t other, const FVM::Point p);
extern FVM::Point operator/(const FVM::fp_t other, const FVM::Point p);
extern FVM::Point operator+(const FVM::fp_t other, const FVM::Point p);
extern std::ostream& operator<<(std::ostream& stream, const FVM::Point p);

// Vector operations for Points
extern FVM::fp_t dot(const FVM::Point p1, const FVM::Point p2);
extern FVM::Point cross(const FVM::Point p1, const FVM::Point p2);
extern FVM::fp_t norm(const FVM::Point p);
extern FVM::fp_t norm2(const FVM::Point p);
extern bool is_close(const FVM::Point p1, const FVM::Point p2);

#endif // FVM_POINT_HPP_