#ifndef RANDOM_H_INCLUDED
#define RANDOM_H_INCLUDED

#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

#if MULTITHREAD_ENABLED == 1
#include <omp.h>
#endif

#include "vector.h"
#include <cmath>
#include <iostream>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

#if MULTITHREAD_ENABLED == 1
void init_random_engines();
#endif

std::pair<double, double> box_muller();

#endif
