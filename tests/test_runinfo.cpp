#include "test.hpp"
#include "hpnc/runinfo.hpp"
#include <sstream>
#include <string>
#ifdef _OPENMP
#include <omp.h>
#endif

static std::string model(const std::string& text) {
    std::istringstream in(text);
    return hpnc::cpu_model_from_cpuinfo(in);
}

TEST(runinfo_cpu_model_parsing) {
    CHECK(model("processor\t: 0\nmodel\t\t: 173\nmodel name\t: Intel(R) Xeon(R) CPU @ 2.30GHz \n"
                "model name\t: second\n") == "Intel(R) Xeon(R) CPU @ 2.30GHz");
    CHECK(model("processor\t: 0\nBogoMIPS\t: 108.00\n\nModel\t\t: Raspberry Pi 5 Model B Rev 1.0\n") ==
          "Raspberry Pi 5 Model B Rev 1.0");
    CHECK(model("processor : 0\nCPU part : 0xd0b\n") == "unknown");  // no model line
    CHECK(model("model name\t:\nmodel name\t: real\n") == "real");     // empty value skipped
    CHECK(model("") == "unknown");
}

TEST(runinfo_keys_in_order_and_filled) {
    const auto info = hpnc::run_info();
    const char* keys[] = {"git_rev", "compiler", "openmp", "cpu_model", "logical_cpus", "omp_max_threads"};
    CHECK(info.size() == sizeof keys / sizeof *keys);
    for (size_t i = 0; i < info.size() && i < sizeof keys / sizeof *keys; ++i) {
        CHECK(info[i].first == keys[i]);
        CHECK(!info[i].second.empty());
    }
#ifdef _OPENMP
    CHECK(info[5].second == std::to_string(omp_get_max_threads()));
#else
    CHECK(info[2].second == "off" && info[5].second == "1");
#endif
}
