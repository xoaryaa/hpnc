#include "hpnc/cli.hpp"
#include "hpnc/csv.hpp"
#include "hpnc/mmio.hpp"
#include "hpnc/poisson.hpp"
#include "hpnc/runinfo.hpp"
#include "hpnc/scaling.hpp"
#include "hpnc/stream.hpp"
#include <cstdio>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#endif

static int max_threads() {
#ifdef _OPENMP
    return omp_get_max_threads();
#else
    return 1;
#endif
}

static int usage() {
    std::fprintf(stderr,
                 "usage: hpnc [info]               build and machine info (key,value CSV)\n"
                 "       hpnc poisson-mtx N FILE   write poisson2d(N) to FILE (Matrix Market)\n"
                 "       hpnc stream [N [REPS]] [--threads 1,2,4]\n"
                 "                                 STREAM copy/triad bandwidth, one CSV row per thread\n"
                 "                                 count (default N = 2^25 doubles per array, REPS = 10)\n");
    return 2;
}

// Parses a positive integer argument; rejects trailing junk, zero and negatives.
static long long parse_positive(const char* s, const char* what) {
    const long long v = hpnc::parse_int(s, what);
    if (v <= 0) throw std::invalid_argument(std::string("bad ") + what + ": '" + s + "'");
    return v;
}

static int run_stream(int argc, char** argv) {
    int pos = 2;  // positional N and REPS, then options
    while (pos < argc && pos < 4 && std::string(argv[pos]).compare(0, 2, "--") != 0) ++pos;
    const hpnc::Options opt(argc, argv, pos, {"threads"});
    const long long n = pos > 2 ? parse_positive(argv[2], "N") : (1LL << 25);
    const long long reps = pos > 3 ? parse_positive(argv[3], "REPS") : 10;
    if (reps > 1000000) throw std::invalid_argument("bad REPS: at most 1000000");
    const std::vector<int> threads =
        opt.has("threads") ? hpnc::parse_thread_list(opt.get("threads", "")) : std::vector<int>{max_threads()};
    std::printf("threads,n,reps,copy_gbs,triad_gbs\n");
    for (int t : threads) {
        const hpnc::ThreadCount guard(t);
        const auto r = hpnc::stream_bench(static_cast<std::size_t>(n), static_cast<int>(reps));
        std::printf("%d,%lld,%lld,%.2f,%.2f\n", t, n, reps, r.copy_gbs, r.triad_gbs);
        std::fflush(stdout);
    }
    return 0;
}

// Build and machine description as key,value CSV, to keep next to results.
static int run_info() {
    hpnc::CsvWriter out(std::cout, {"key", "value"});
    for (const auto& kv : hpnc::run_info()) out.row({kv.first, kv.second});
    return 0;
}

int main(int argc, char** argv) {
    if (argc == 1) return run_info();
    const std::string cmd = argv[1];
    try {
        if (cmd == "info" && argc == 2) return run_info();
        if (cmd == "poisson-mtx" && argc == 4) {
            const long long n = parse_positive(argv[2], "N");
            if (n > 20724) throw std::invalid_argument("bad N: at most 20724 (5N^2 nonzeros must fit in an int)");
            hpnc::write_matrix_market(argv[3], hpnc::poisson2d(static_cast<int>(n)));
            return 0;
        }
        if (cmd == "stream") return run_stream(argc, argv);
    } catch (const std::exception& e) {
        std::fprintf(stderr, "hpnc: %s\n", e.what());
        return 1;
    }
    return usage();
}
