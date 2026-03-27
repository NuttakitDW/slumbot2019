// Compatibility shims for building on MinGW/Windows
#ifndef MINGW_COMPAT_H
#define MINGW_COMPAT_H

#if defined(__MINGW32__) || defined(__MINGW64__)

#include <stdlib.h>
#include <random>
#include <mutex>

// MinGW lacks drand48_r / srand48_r / struct drand48_data.
// Provide thread-safe replacements using C++ <random>.

struct drand48_data {
  std::mt19937_64 engine;
};

static inline int srand48_r(long int seedval, struct drand48_data *buffer) {
  buffer->engine.seed(static_cast<std::mt19937_64::result_type>(seedval));
  return 0;
}

static inline int drand48_r(struct drand48_data *buffer, double *result) {
  std::uniform_real_distribution<double> dist(0.0, 1.0);
  *result = dist(buffer->engine);
  return 0;
}

// Also provide non-reentrant versions if needed
#ifndef srand48
static inline void srand48(long int seedval) {
  srand((unsigned int)seedval);
}
#endif

#ifndef drand48
static inline double drand48(void) {
  return (double)rand() / ((double)RAND_MAX + 1.0);
}
#endif

#endif // __MINGW32__ || __MINGW64__
#endif // MINGW_COMPAT_H
