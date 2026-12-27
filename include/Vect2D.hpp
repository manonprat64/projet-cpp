#ifndef VECT2D_HPP
#define VECT2D_HPP
#include <cmath>

struct Vect2D {
    float x = 0, y = 0;
    Vect2D() = default;
    Vect2D(float x, float y) : x(x), y(y) {}

    Vect2D operator+(const Vect2D& v) const { return {x + v.x, y + v.y}; }
    Vect2D operator-(const Vect2D& v) const { return {x - v.x, y - v.y}; }
    Vect2D operator*(float k) const { return {x * k, y * k}; }
    Vect2D& operator+=(const Vect2D& v) { x += v.x; y += v.y; return *this; }

    float dot(const Vect2D& v) const { return x * v.x + y * v.y; }
    float norm() const { return std::sqrt(x * x + y * y); }
    Vect2D normalized() const { float n = norm(); return n > 0 ? Vect2D(x / n, y / n) : Vect2D(); }
};
#endif