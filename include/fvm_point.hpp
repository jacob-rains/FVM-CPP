// fvm_point.hpp: Header file defining methods relevant to 3-D points.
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
