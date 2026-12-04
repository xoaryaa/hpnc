#include "test.hpp"
#include "hpnc/stream.hpp"
#include <stdexcept>

TEST(stream_kernels_compute_expected_values) {
    // a: 1 -> 5 -> 17 -> 53 over three repetitions; all values exact in double.
    const auto r = hpnc::stream_bench(1000, 3);
    CHECK(r.checksum == 53.0 * 1000);
    CHECK(r.copy_gbs > 0 && r.triad_gbs > 0);
    CHECK(hpnc::stream_bench(1, 1).checksum == 5.0);
}

TEST(stream_rejects_bad_arguments) {
    bool threw = false;
    try { hpnc::stream_bench(0, 1); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);
    threw = false;
    try { hpnc::stream_bench(10, 0); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);
}
