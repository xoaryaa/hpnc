#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace hpnc {
// Seconds on a monotonic clock (std::chrono::steady_clock); only differences
// between two calls are meaningful.
double wall_time();

// Summary of repeated timings, all in seconds. The minimum is the usual
// figure for bandwidth and throughput (least disturbed by other processes);
// the median shows how typical it is.
struct TimingStats {
    int reps;
    double min, median, mean, max;
};

// Summarises samples (in any order). The median of an even count is the mean
// of the two middle values. Throws std::invalid_argument if samples is empty
// or contains a negative or non-finite value.
TimingStats summarize(std::vector<double> samples);

// Throws std::invalid_argument unless reps >= 1 and warmup >= 0.
void check_time_repeated_args(int reps, int warmup);

// Calls f() `warmup` times untimed (first touch, caches, thread start-up),
// then `reps` times, each timed on its own, and summarises those reps.
template <class F>
TimingStats time_repeated(F&& f, int reps, int warmup = 1) {
    check_time_repeated_args(reps, warmup);
    for (int i = 0; i < warmup; ++i) f();
    std::vector<double> t(static_cast<std::size_t>(reps));
    for (auto& s : t) {
        const double t0 = wall_time();
        f();
        s = wall_time() - t0;
    }
    return summarize(std::move(t));
}
}  // namespace hpnc
