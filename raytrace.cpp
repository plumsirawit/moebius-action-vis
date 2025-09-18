#include "base.h"

#if MULTITHREAD_ENABLED == 1
#include <omp.h>
#endif

Vec3 Scene::raytrace(Vec2 coord) {
    Geometry *st = nullptr;
    for (const auto objptr : objs) {
        if (objptr->hit(coord))
            st = objptr;
    }
    if (st == nullptr)
        return Vec3(0, 0, 0);
    return st->handle_raytrace(coord);
}

Vec3 Scene::pathtrace(Vec2 coord, double cell_width, double cell_height) {
    Vec3 acc(0, 0, 0);
#if MULTITHREAD_ENABLED == 1
#pragma omp parallel for
#endif
    for (int sample = 0; sample < N_PATHTRACE_SAMPLES; sample++) {
        std::pair<double, double> rndbm = box_muller();
        Vec2 adjustment(rndbm.first / (2 * M_PI) * cell_width,
                        rndbm.second / (2 * M_PI) * cell_height);
        Vec2 new_coord = coord + adjustment;
        acc = acc + raytrace(new_coord);
    }
    return acc / N_PATHTRACE_SAMPLES;
}