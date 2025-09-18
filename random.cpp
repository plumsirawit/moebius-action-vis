#include "random.h"

static std::default_random_engine engine;
static std::uniform_real_distribution<double> uniform(0, 1);

static std::random_device r;
static std::vector<std::default_random_engine> generators;

#if MULTITHREAD_ENABLED == 1

/**
 * Reference: https://stackoverflow.com/a/37321005/8757529
 */

void init_random_engines() {
    for (int i = 0, N = omp_get_max_threads(); i < N; ++i) {
        generators.emplace_back(std::default_random_engine(r()));
    }
}

#endif

std::pair<double, double> double_uniform() {
#if MULTITHREAD_ENABLED == 1
    std::default_random_engine &eng = generators[omp_get_thread_num()];
#else
    std::default_random_engine &eng = engine;
#endif
    double r1 = uniform(eng);
    double r2 = uniform(eng);
    return std::make_pair(r1, r2);
}

std::pair<double, double> box_muller() {
    double r1, r2;
    std::tie(r1, r2) = double_uniform();
    return std::make_pair(sqrt(-2 * log(r1)) * cos(2 * M_PI * r2),
                          sqrt(-2 * log(r1)) * sin(2 * M_PI * r2));
}
