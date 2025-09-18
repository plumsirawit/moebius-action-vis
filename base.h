#ifndef BASE_H_INCLUDED
#define BASE_H_INCLUDED

#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

#ifndef N_PATHTRACE_SAMPLES
#define N_PATHTRACE_SAMPLES 10
#endif

#include "random.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <vector>

/**
 * Reminder to self:
 * The function handle_raytrace gets a reference of the current scene, the
 * incoming ray towards the sphere, the number indicating how many times should
 * we bounce the light more, and then t is the number such that the ray OA hits
 * the sphere at O + (OA normalized) * t.
 *
 * This note is added to avoid forgetting about the definition of t.
 */

class Scene;

class Geometry {
  public:
    Scene *scene;
    Geometry() : scene(nullptr) {}
    virtual ~Geometry() {};
    virtual bool hit(Vec2 coord) = 0;
    virtual Vec3 handle_raytrace(Vec2 coord) = 0;
};

class PolynomialXY {
  public:
    std::map<std::pair<int, int>, double> coeffs;
    PolynomialXY(std::map<std::pair<int, int>, double> c);
    double evaluate(double x, double y);
};

class AlgebraicVariety : public Geometry {
  public:
    std::vector<PolynomialXY> ideal;
    double HIT_EPS = 1e-2;
    AlgebraicVariety(std::vector<PolynomialXY> i);
    ~AlgebraicVariety() override {}
    virtual bool hit(Vec2 coord) override;
    virtual Vec3 handle_raytrace(Vec2 coord) override;
};

class Axis : public Geometry {
  public:
    double HIT_EPS = 1e-2;
    Axis();
    ~Axis() override {}
    virtual bool hit(Vec2 coord) override;
    virtual Vec3 handle_raytrace(Vec2 coord) override;
};

class Region : public Geometry {
  public:
    std::function<bool(Vec2)> pred;
    Region(std::function<bool(Vec2)> f);
    ~Region() override {}
    virtual bool hit(Vec2 coord) override;
    virtual Vec3 handle_raytrace(Vec2 coord) override;
};

class Point : public AlgebraicVariety {
  public:
    Vec2 data;
    Point() : AlgebraicVariety({}), data() { HIT_EPS = 0.02; };
    Point(Vec2 p);
    ~Point() override {}
};

class Scene {
  public:
    std::vector<Geometry *> objs;
    Scene();
    ~Scene();
    void add_object(AlgebraicVariety v);
    void add_object(Axis v);
    void add_object(Region r);
    void add_object(Point p);
    Vec3 raytrace(Vec2 coord);
    Vec3 pathtrace(Vec2 coord, double cell_width, double cell_height);
    std::vector<unsigned char> render(int W, int H, double xmin, double xmax,
                                      double ymin, double ymax);
};

#endif
