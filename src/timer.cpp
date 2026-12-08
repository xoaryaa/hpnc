#include "hpnc/timer.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>

namespace hpnc {
double wall_time() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

TimingStats summarize(std::vector<double> samples) {
    if (samples.empty()) throw std::invalid_argument("summarize: no samples");
    for (double s : samples)
        if (!std::isfinite(s) || s < 0) throw std::invalid_argument("summarize: negative or non-finite sample");
    std::sort(samples.begin(), samples.end());
    const std::size_t n = samples.size();
    double sum = 0.0;
    for (double s : samples) sum += s;
    const double median = n % 2 ? samples[n / 2] : 0.5 * (samples[n / 2 - 1] + samples[n / 2]);
    return {static_cast<int>(n), samples.front(), median, sum / static_cast<double>(n), samples.back()};
}

void check_time_repeated_args(int reps, int warmup) {
    if (reps < 1 || warmup < 0) throw std::invalid_argument("time_repeated: need reps >= 1 and warmup >= 0");
}
}  // namespace hpnc
