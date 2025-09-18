#include "moebius.h"

Mat22::Mat22(double a, double b, double c, double d) : a(a), b(b), c(c), d(d) {}

double Mat22::det() { return a * d - b * c; }
Mat22 operator*(double d, const Mat22 &m) {
    return Mat22(d * m.a, d * m.b, d * m.c, d * m.d);
}
Mat22 operator*(const Mat22 &left, const Mat22 &right) {
    return Mat22(left.a * right.a + left.b * right.c,
                 left.a * right.b + left.b * right.d,
                 left.c * right.a + left.d * right.c,
                 left.c * right.b + left.d * right.d);
}
Mat22 Mat22::inv() { return (1.0 / det()) * Mat22(d, -b, -c, a); }

std::complex<double> Mat22::act(std::complex<double> z) {
    return (a * z + b) / (c * z + d);
}
TangentBundle Mat22::act(TangentBundle t) {
    return TangentBundle(
        {act(t.first), t.second / (c * t.first + d) / (c * t.first + d)});
}

void extended_euclidean(int a, int b, int &g, int &x, int &y) {
    if (b == 0) {
        g = a;
        x = 1;
        y = 0;
        return;
    }
    int q = a / b;
    int r = a - b * q;
    extended_euclidean(b, r, g, x, y);
    int yy = x - y * q;
    x = y;
    y = yy;
}

int gcd(int x, int y) {
    int _, __, g;
    extended_euclidean(x, y, g, _, __);
    return g;
}

Mat22 get_to_fund_domain(std::complex<double> z) {
    double r = 2 * std::abs(z);
    double mn = std::numeric_limits<double>::max();
    int mnc = 1;
    int mnd = 0;
    for (int c = -r / std::abs(z.imag()) - 5; c <= r / std::abs(z.imag()) + 5;
         c++) {
        if (r * r - c * c * z.imag() * z.imag() < 0)
            continue;
        for (int d =
                 -c * z.real() - sqrt(r * r - c * c * z.imag() * z.imag()) - 5;
             d <= -c * z.real() + sqrt(r * r - c * c * z.imag() * z.imag()) + 5;
             d++) {
            double val = std::abs(((double)c) * z + (double)d);
            val = val * val;
            if (val < EPS)
                continue;
            if (gcd(c, d) != 1)
                continue;
            if (val < mn) {
                mn = val;
                mnc = c;
                mnd = d;
            }
        }
    }
    int g, x, y;
    extended_euclidean(mnc, mnd, g, x, y);
    if (g == -1) {
        x *= -1;
        y *= -1;
    }
    int a = y;
    int b = -x;
    Mat22 mat(a, b, mnc, mnd);
    z = mat.act(z);
    if (std::abs(z.real()) > 0.5) {
        Mat22 h(1, -floor(z.real()), 0, 1);
        z = h.act(z);
        mat = h * mat;
    }
    if (z.real() > 0.5) {
        Mat22 h(1, -1, 0, 1);
        z = h.act(z);
        mat = h * mat;
    }
    if (std::abs(z) < 1) {
        throw "FAIL";
    }
    return mat;
}