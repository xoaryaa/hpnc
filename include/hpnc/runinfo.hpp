#pragma once
#include <istream>
#include <string>
#include <utility>
#include <vector>

namespace hpnc {
// Where a result came from, so every benchmark number can be labelled with the
// build and machine that produced it: (key, value) pairs in a fixed order,
// with keys git_rev, compiler, openmp, cpu_model, logical_cpus, omp_max_threads.
// Unknown values are "unknown".
std::vector<std::pair<std::string, std::string>> run_info();

// The first "model name" (x86) or "Model" (Raspberry Pi and similar) value in
// a /proc/cpuinfo listing, with surrounding whitespace removed; "unknown" if
// there is none.
std::string cpu_model_from_cpuinfo(std::istream& in);
}  // namespace hpnc
