#include "vector.h"

const double EPS = 1e-6;

Vec2::Vec2(double x, double y) {
    data[0] = x;
    data[1] = y;
}
double Vec2::norm2() const { return data[0] * data[0] + data[1] * data[1]; }
double Vec2::norm() const { return sqrt(norm2()); }
void Vec2::normalize() {
    double n = norm();
    data[0] /= n;
    data[1] /= n;
}
double Vec2::operator[](int i) const { return data[i]; };
double &Vec2::operator[](int i) { return data[i]; };

Vec2 operator+(const Vec2 &a, const Vec2 &b) {
    return Vec2(a[0] + b[0], a[1] + b[1]);
}
Vec2 operator-(const Vec2 &a, const Vec2 &b) {
    return Vec2(a[0] - b[0], a[1] - b[1]);
}
Vec2 operator*(const double a, const Vec2 &b) {
    return Vec2(a * b[0], a * b[1]);
}
Vec2 operator*(const Vec2 &a, const double b) {
    return Vec2(a[0] * b, a[1] * b);
}
Vec2 operator/(const Vec2 &a, const double b) {
    return Vec2(a[0] / b, a[1] / b);
}
double dot(const Vec2 &a, const Vec2 &b) { return a[0] * b[0] + a[1] * b[1]; }
double cross(const Vec2 &a, const Vec2 &b) { return a[0] * b[1] - a[1] * b[0]; }

Vec3::Vec3(double x, double y, double z) {
    data[0] = x;
    data[1] = y;
    data[2] = z;
}
double Vec3::norm2() const {
    return data[0] * data[0] + data[1] * data[1] + data[2] * data[2];
}
double Vec3::norm() const { return sqrt(norm2()); }
void Vec3::normalize() {
    double n = norm();
    data[0] /= n;
    data[1] /= n;
    data[2] /= n;
}
double Vec3::operator[](int i) const { return data[i]; };
double &Vec3::operator[](int i) { return data[i]; };

Vec3 operator+(const Vec3 &a, const Vec3 &b) {
    return Vec3(a[0] + b[0], a[1] + b[1], a[2] + b[2]);
}
Vec3 operator-(const Vec3 &a, const Vec3 &b) {
    return Vec3(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
}
Vec3 operator*(const double a, const Vec3 &b) {
    return Vec3(a * b[0], a * b[1], a * b[2]);
}
Vec3 operator*(const Vec3 &a, const double b) {
    return Vec3(a[0] * b, a[1] * b, a[2] * b);
}
Vec3 operator/(const Vec3 &a, const double b) {
    return Vec3(a[0] / b, a[1] / b, a[2] / b);
}
double dot(const Vec3 &a, const Vec3 &b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
Vec3 cross(const Vec3 &a, const Vec3 &b) {
    return Vec3(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
                a[0] * b[1] - a[1] * b[0]);
}
