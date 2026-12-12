#include "hpnc/runinfo.hpp"
#include <fstream>
#include <thread>
#ifdef _OPENMP
#include <omp.h>
#endif
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif

#ifndef HPNC_GIT_REV
#define HPNC_GIT_REV "unknown"  // set by the Makefile
#endif

namespace hpnc {
static std::string trim(const std::string& s) {
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return "";
    return s.substr(b, s.find_last_not_of(" \t\r\n") - b + 1);
}

std::string cpu_model_from_cpuinfo(std::istream& in) {
    std::string line;
    while (std::getline(in, line)) {
        const auto colon = line.find(':');
        if (colon == std::string::npos) continue;
        const std::string key = trim(line.substr(0, colon));
        const std::string value = trim(line.substr(colon + 1));
        if ((key == "model name" || key == "Model") && !value.empty()) return value;
    }
    return "unknown";
}

static std::string cpu_model() {
#ifdef __APPLE__
    char buf[256];
    size_t len = sizeof buf;
    if (sysctlbyname("machdep.cpu.brand_string", buf, &len, nullptr, 0) == 0) return trim(buf);
    return "unknown";
#else
    std::ifstream f("/proc/cpuinfo");
    return cpu_model_from_cpuinfo(f);
#endif
}

std::vector<std::pair<std::string, std::string>> run_info() {
#if defined(__clang__)
    const std::string compiler = trim("clang " __clang_version__);
#elif defined(__GNUC__)
    const std::string compiler = "GCC " __VERSION__;
#else
    const std::string compiler = "unknown";
#endif
#ifdef _OPENMP
    const std::string openmp = std::to_string(_OPENMP);  // spec date, e.g. 201511 = OpenMP 4.5
    const int omp_threads = omp_get_max_threads();
#else
    const std::string openmp = "off";
    const int omp_threads = 1;
#endif
    const unsigned cpus = std::thread::hardware_concurrency();  // 0 if unknown
    return {{"git_rev", HPNC_GIT_REV},
            {"compiler", compiler},
            {"openmp", openmp},
            {"cpu_model", cpu_model()},
            {"logical_cpus", cpus ? std::to_string(cpus) : "unknown"},
            {"omp_max_threads", std::to_string(omp_threads)}};
}
}  // namespace hpnc
