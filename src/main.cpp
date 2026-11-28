#include <cstdio>
#ifdef _OPENMP
#include <omp.h>
#endif

int main() {
#ifdef _OPENMP
    std::printf("hpnc: OpenMP enabled, max threads = %d\n", omp_get_max_threads());
#else
    std::printf("hpnc: serial build (OpenMP disabled)\n");
#endif
    return 0;
}
