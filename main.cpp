#include "base.h"

#define _CRT_SECURE_NO_WARNINGS 1
#include "moebius.h"
#include <iostream>
#include <map>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int main(int argc, char *argv[]) {
    std::cout << "Running with MULTITHREAD = " << MULTITHREAD_ENABLED
              << std::endl;
#if MULTITHREAD_ENABLED == 1
    init_random_engines();
#endif
    int W = 1024;
    int H = 512;
    Scene scene;
    // std::map<std::pair<int, int>, double> coeffs;
    // coeffs[{0, 2}] = 1;
    // coeffs[{3, 0}] = 1;
    // coeffs[{1, 0}] = -1;
    // scene.add_object(AlgebraicVariety({PolynomialXY(coeffs)}));
    scene.add_object(Axis());
    scene.add_object(Region([](Vec2 coord) {
        return fabs(coord[0]) <= 0.5 && coord.norm2() >= 1;
    }));
    // Trajectory
    for (int rep = 0; rep < 100; rep++) {
        Point p(Vec2(0.2, std::exp((rep - 50) / 10.0)));
        scene.add_object(p);
        auto fp =
            get_to_fund_domain(std::complex<double>(p.data[0], p.data[1]));
        auto zz = fp.act(std::complex<double>(p.data[0], p.data[1]));
        scene.add_object(Point(Vec2(zz.real(), zz.imag())));
    }
    std::vector<unsigned char> image = scene.render(W, H, -4, 4, -2, 2);
    std::string fname = "image.png";
    stbi_write_png(fname.c_str(), W, H, 3, &image[0], 0);
    return 0;
}