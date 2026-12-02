#include "hpnc/mmio.hpp"
#include "hpnc/poisson.hpp"
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string>
#ifdef _OPENMP
#include <omp.h>
#endif

static int usage() {
    std::fprintf(stderr,
                 "usage: hpnc                      print build info\n"
                 "       hpnc poisson-mtx N FILE   write poisson2d(N) to FILE (Matrix Market)\n");
    return 2;
}

int main(int argc, char** argv) {
    if (argc == 1) {
#ifdef _OPENMP
        std::printf("hpnc: OpenMP enabled, max threads = %d\n", omp_get_max_threads());
#else
        std::printf("hpnc: serial build (OpenMP disabled)\n");
#endif
        return 0;
    }
    if (std::string(argv[1]) != "poisson-mtx" || argc != 4) return usage();
    try {
        const int n = std::atoi(argv[2]);
        hpnc::write_matrix_market(argv[3], hpnc::poisson2d(n));
    } catch (const std::exception& e) {
        std::fprintf(stderr, "hpnc: %s\n", e.what());
        return 1;
    }
    return 0;
}
