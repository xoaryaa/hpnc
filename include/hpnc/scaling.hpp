#pragma once
#include "hpnc/timer.hpp"
#include <string>
#include <vector>

namespace hpnc {
// Thread counts for a strong-scaling sweep from a list like "1,2,4,8": positive,
// strictly increasing, at most 4096. Throws std::invalid_argument otherwise.
std::vector<int> parse_thread_list(const std::string& s);

// Sets the OpenMP thread count for the guard's lifetime and restores the
// previous count afterwards. In a serial build only 1 is accepted, so a sweep
// never reports serial timings as parallel ones. Throws std::invalid_argument
// for a count below 1 (or above 1 without OpenMP).
class ThreadCount {
public:
    explicit ThreadCount(int threads);
    ~ThreadCount();
    ThreadCount(const ThreadCount&) = delete;
    ThreadCount& operator=(const ThreadCount&) = delete;

private:
    int previous_;
};

// One row of a strong-scaling table. Speedup and efficiency are relative to the
// first row and use the minimum times: speedup = min_0 / min, efficiency =
// speedup * threads_0 / threads (1 for perfect scaling).
struct ScalingPoint {
    int threads;
    TimingStats time;
    double speedup, efficiency;
};

// Fills in speedup and efficiency for timings measured at the given thread
// counts. Throws std::invalid_argument if the sizes differ or are zero.
std::vector<ScalingPoint> scaling_table(const std::vector<int>& threads, const std::vector<TimingStats>& times);

// Times f() with time_repeated(f, reps, warmup) once per thread count; the same
// fixed-size problem at every count, i.e. strong scaling.
template <class F>
std::vector<ScalingPoint> strong_scaling(const std::vector<int>& threads, F&& f, int reps, int warmup = 1) {
    std::vector<TimingStats> times;
    for (int t : threads) {
        ThreadCount guard(t);
        times.push_back(time_repeated(f, reps, warmup));
    }
    return scaling_table(threads, times);
}
}  // namespace hpnc
