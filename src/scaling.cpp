#include "hpnc/scaling.hpp"
#include "hpnc/cli.hpp"
#include <stdexcept>
#ifdef _OPENMP
#include <omp.h>
#endif

namespace hpnc {
std::vector<int> parse_thread_list(const std::string& s) {
    std::vector<int> out;
    std::size_t start = 0;
    while (true) {
        const std::size_t comma = s.find(',', start);
        const std::string item = s.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
        const long long t = parse_int(item, "thread count");
        if (t < 1 || t > 4096) throw std::invalid_argument("thread count must be in [1, 4096]: '" + item + "'");
        if (!out.empty() && t <= out.back())
            throw std::invalid_argument("thread counts must be strictly increasing: '" + s + "'");
        out.push_back(static_cast<int>(t));
        if (comma == std::string::npos) return out;
        start = comma + 1;
    }
}

ThreadCount::ThreadCount(int threads) {
#ifdef _OPENMP
    if (threads < 1) throw std::invalid_argument("thread count must be >= 1");
    previous_ = omp_get_max_threads();
    omp_set_num_threads(threads);
#else
    if (threads != 1) throw std::invalid_argument("serial build: only 1 thread is available");
    previous_ = 1;
#endif
}

ThreadCount::~ThreadCount() {
#ifdef _OPENMP
    omp_set_num_threads(previous_);
#else
    (void)previous_;
#endif
}

std::vector<ScalingPoint> scaling_table(const std::vector<int>& threads, const std::vector<TimingStats>& times) {
    if (threads.empty() || threads.size() != times.size())
        throw std::invalid_argument("scaling_table: need one timing per thread count");
    std::vector<ScalingPoint> out;
    for (std::size_t i = 0; i < threads.size(); ++i) {
        const double s = times[0].min / times[i].min;
        out.push_back({threads[i], times[i], s, s * threads[0] / threads[i]});
    }
    return out;
}
}  // namespace hpnc
