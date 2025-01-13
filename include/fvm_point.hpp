#ifndef FVM_POINT_HPP_
#define FVM_POINT_HPP_

#include <string>
#include <iostream>
#include "fvm_basic.hpp"

namespace FVM {

struct Point {
    // Member variables
    double x;
    double y;
    double z;

    // Constructors
    Point() : x(0), y(0), z(0) {}
    Point(const double x, const double y, const double z)
    : x(x), y(y), z(z) {}
    Point(const Point& p) : x(p.x), y(p.y), z(p.z) {}

    // I/O
    std::string to_string() const;

    // Operator overloads
    Point operator-() const;
    Point operator+(const Point other) const;
    Point operator-(const Point other) const;
    Point operator+(const double other) const;
    Point operator-(const double other) const;
    Point operator*(const double other) const;
    Point operator/(const double other) const;

    // Operator assignment overloads
    Point& operator+=(const Point other);
    Point& operator-=(const Point other);
    Point& operator+=(const double other);
    Point& operator-=(const double other);
    Point& operator*=(const double other);
    Point& operator/=(const double other);

    // Extrema
    double max() const;
    double min() const;
};

}

// Right-hand point operator overloads
extern FVM::Point operator+(const double other, const FVM::Point p);
extern FVM::Point operator*(const double other, const FVM::Point p);
extern FVM::Point operator-(const double other, const FVM::Point p);
extern FVM::Point operator/(const double other, const FVM::Point p);
extern FVM::Point operator+(const double other, const FVM::Point p);
extern std::ostream& operator<<(std::ostream& stream, const FVM::Point p);

// Vector operations for Points
extern double dot(const FVM::Point p1, const FVM::Point p2);
extern FVM::Point cross(const FVM::Point p1, const FVM::Point p2);
extern double norm(const FVM::Point p);
extern double norm2(const FVM::Point p);
extern bool is_close(const FVM::Point p1, const FVM::Point p2);

#endif // FVM_POINT_HPP_