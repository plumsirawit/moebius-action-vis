#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

#include <cmath>

extern const double EPS;
class Vec2 {
  public:
    Vec2(double x = 0, double y = 0);
    double norm2() const;
    double norm() const;
    void normalize();
    double operator[](int i) const;
    double &operator[](int i);
    double data[2];
};

Vec2 operator+(const Vec2 &a, const Vec2 &b);
Vec2 operator-(const Vec2 &a, const Vec2 &b);
Vec2 operator*(const double a, const Vec2 &b);
Vec2 operator*(const Vec2 &a, const double b);
Vec2 operator/(const Vec2 &a, const double b);
double dot(const Vec2 &a, const Vec2 &b);
double cross(const Vec2 &a, const Vec2 &b);

class Vec3 {
  public:
    Vec3(double x = 0, double y = 0, double z = 0);
    double norm2() const;
    double norm() const;
    void normalize();
    double operator[](int i) const;
    double &operator[](int i);
    double data[3];
};

Vec3 operator+(const Vec3 &a, const Vec3 &b);
Vec3 operator-(const Vec3 &a, const Vec3 &b);
Vec3 operator*(const double a, const Vec3 &b);
Vec3 operator*(const Vec3 &a, const double b);
Vec3 operator/(const Vec3 &a, const double b);
double dot(const Vec3 &a, const Vec3 &b);
Vec3 cross(const Vec3 &a, const Vec3 &b);

#endif