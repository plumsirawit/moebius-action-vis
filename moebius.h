#ifndef MOEBIUS_H_INCLUDED
#define MOEBIUS_H_INCLUDED

#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

#include "vector.h"
#include <complex>

class TangentBundle
    : public std::pair<std::complex<double>, std::complex<double>> {
  public:
    TangentBundle(std::pair<std::complex<double>, std::complex<double>> p)
        : std::pair<std::complex<double>, std::complex<double>>(p) {}
};

class Mat22 {
  public:
    double a, b, c, d;
    Mat22(double a, double b, double c, double d);
    double det();
    Mat22 inv();
    std::complex<double> act(std::complex<double> z);
    TangentBundle act(TangentBundle t);
};

Mat22 get_to_fund_domain(std::complex<double> z);

#endif