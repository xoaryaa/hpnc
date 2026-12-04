#include "hpnc/stream.hpp"
#include <algorithm>
#include <chrono>
#include <memory>
#include <stdexcept>

namespace hpnc {
static double now() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

StreamResult stream_bench(std::size_t n, int reps) {
    if (n == 0 || reps < 1) throw std::invalid_argument("stream_bench: need n > 0 and reps >= 1");
    // new double[] leaves the memory untouched, so the parallel loop below does the first touch.
    std::unique_ptr<double[]> a(new double[n]), b(new double[n]), c(new double[n]);
    const long long m = static_cast<long long>(n);
#pragma omp parallel for schedule(static)
    for (long long i = 0; i < m; ++i) { a[i] = 1.0; b[i] = 2.0; c[i] = 0.0; }

    double best_copy = 1e300, best_triad = 1e300;
    for (int r = 0; r < reps; ++r) {
        double t = now();
#pragma omp parallel for schedule(static)
        for (long long i = 0; i < m; ++i) c[i] = a[i];
        best_copy = std::min(best_copy, now() - t);
        t = now();
#pragma omp parallel for schedule(static)
        for (long long i = 0; i < m; ++i) a[i] = b[i] + 3.0 * c[i];
        best_triad = std::min(best_triad, now() - t);
    }
    double sum = 0.0;
#pragma omp parallel for schedule(static) reduction(+ : sum)
    for (long long i = 0; i < m; ++i) sum += a[i];
    const double bytes = 8.0 * static_cast<double>(n);
    return {2 * bytes / best_copy / 1e9, 3 * bytes / best_triad / 1e9, sum};
}
}  // namespace hpnc
