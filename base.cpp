#include "base.h"

Scene::Scene() {}

PolynomialXY::PolynomialXY(std::map<std::pair<int, int>, double> c)
    : coeffs(c) {}

double PolynomialXY::evaluate(double x, double y) {
    double sum = 0.0;
    for (auto it : coeffs) {
        int px = it.first.first;
        int py = it.first.second;
        double c = it.second;
        double bx = 1.0;
        for (int i = 0; i < px; i++)
            bx *= x;
        double by = 1.0;
        for (int i = 0; i < py; i++)
            by *= y;
        sum += bx * by * c;
    }
    return sum;
}

AlgebraicVariety::AlgebraicVariety(std::vector<PolynomialXY> i) : ideal(i) {}
bool AlgebraicVariety::hit(Vec2 coord) {
    double x = coord[0];
    double y = coord[1];
    double mx = 0.0;
    for (auto &poly : ideal) {
        double val = fabs(poly.evaluate(x, y));
        mx = std::max(mx, val);
    }
    if (mx < HIT_EPS) {
        return true;
    } else {
        return false;
    }
}
Vec3 AlgebraicVariety::handle_raytrace(Vec2 ray) {
    if (hit(ray))
        return Vec3(1, 1, 1);
    else
        return Vec3(0, 0, 0);
}

void Scene::add_object(AlgebraicVariety v) {
    objs.push_back(new AlgebraicVariety(v));
    objs.back()->scene = this;
}

Axis::Axis() {}
bool Axis::hit(Vec2 coord) {
    return fabs(coord[0]) < HIT_EPS || fabs(coord[1]) < HIT_EPS;
}
Vec3 Axis::handle_raytrace(Vec2 ray) {
    if (hit(ray))
        return Vec3(1, 0.6, 0.6);
    else
        return Vec3(0, 0, 0);
}
void Scene::add_object(Axis a) {
    objs.push_back(new Axis(a));
    objs.back()->scene = this;
}

Region::Region(std::function<bool(Vec2)> f) : pred(f) {}
bool Region::hit(Vec2 coord) { return pred(coord); }
Vec3 Region::handle_raytrace(Vec2 ray) {
    if (hit(ray))
        return Vec3(0.3, 0.6, 0.3);
    else
        return Vec3(0, 0, 0);
}
void Scene::add_object(Region r) {
    objs.push_back(new Region(r));
    objs.back()->scene = this;
}

Point::Point(Vec2 p) : Point() {
    data = p;
    std::map<std::pair<int, int>, double> c1, c2;
    c1[{1, 0}] = 1.0;
    c1[{0, 0}] = -p[0];
    c2[{0, 1}] = 1.0;
    c2[{0, 0}] = -p[1];
    PolynomialXY p1(c1), p2(c2);
    ideal = {p1, p2};
}
void Scene::add_object(Point p) {
    objs.push_back(new Point(p));
    objs.back()->scene = this;
}

std::vector<unsigned char> Scene::render(int W, int H, double xmin, double xmax,
                                         double ymin, double ymax) {
    std::vector<unsigned char> image(W * H * 3, 0);
    double canvas_width = xmax - xmin;
    double canvas_height = ymax - ymin;
    double cell_width = canvas_width / W;
    double cell_height = canvas_height / H;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            Vec2 pixel_coord(xmin + (j + 0.5) * cell_width,
                             ymax - (i + 0.5) * cell_height);
            Vec3 col = pathtrace(pixel_coord, cell_width, cell_height);
            image[(i * W + j) * 3 + 0] =
                std::min((int)(col.data[0] * 255), 255);
            image[(i * W + j) * 3 + 1] =
                std::min((int)(col.data[1] * 255), 255);
            image[(i * W + j) * 3 + 2] =
                std::min((int)(col.data[2] * 255), 255);
        }
    }
    return image;
}

Scene::~Scene() {
    for (auto ptr : objs)
        delete ptr;
}