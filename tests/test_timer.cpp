#include "test.hpp"
#include "hpnc/timer.hpp"
#include <limits>
#include <stdexcept>
#include <vector>

TEST(timer_summarize_odd_and_even_counts) {
    const auto a = hpnc::summarize({3.0, 1.0, 2.0});
    CHECK(a.reps == 3);
    CHECK(a.min == 1.0 && a.median == 2.0 && a.mean == 2.0 && a.max == 3.0);
    const auto b = hpnc::summarize({4.0, 1.0, 3.0, 2.0});
    CHECK(b.reps == 4 && b.median == 2.5 && b.mean == 2.5);
    const auto c = hpnc::summarize({0.5});
    CHECK(c.min == 0.5 && c.median == 0.5 && c.max == 0.5);
}

TEST(timer_summarize_rejects_bad_samples) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const std::vector<std::vector<double>> bad = {{}, {1.0, -1e-9}, {nan}, {std::numeric_limits<double>::infinity()}};
    for (const auto& s : bad) {
        bool threw = false;
        try { hpnc::summarize(s); } catch (const std::invalid_argument&) { threw = true; }
        CHECK(threw);
    }
}

TEST(timer_time_repeated_calls_and_orders) {
    int calls = 0;
    const auto s = hpnc::time_repeated([&] { ++calls; }, 5, 2);
    CHECK(calls == 7);
    CHECK(s.reps == 5);
    CHECK(0 <= s.min && s.min <= s.median && s.median <= s.max && s.min <= s.mean && s.mean <= s.max);
    const double t0 = hpnc::wall_time();
    CHECK(hpnc::wall_time() >= t0);

    calls = 0;
    bool threw = false;
    try { hpnc::time_repeated([&] { ++calls; }, 0); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw && calls == 0);
    threw = false;
    try { hpnc::time_repeated([&] { ++calls; }, 1, -1); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw && calls == 0);
}
