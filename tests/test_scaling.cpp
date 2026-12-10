#include "test.hpp"
#include "hpnc/scaling.hpp"
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#endif

TEST(scaling_parse_thread_list) {
    CHECK(hpnc::parse_thread_list("1,2,4,8") == (std::vector<int>{1, 2, 4, 8}));
    CHECK(hpnc::parse_thread_list("3") == (std::vector<int>{3}));
    for (const char* bad : {"", "1,", ",1", "1,,2", "2,1", "1,1", "0", "-1", "1, 2", "4097", "a"}) {
        bool threw = false;
        try { hpnc::parse_thread_list(bad); } catch (const std::invalid_argument&) { threw = true; }
        if (!threw) CHECK(std::string("accepted: ") + bad == "");
    }
}

TEST(scaling_table_speedup_and_efficiency) {
    auto st = [](double m) { return hpnc::TimingStats{1, m, m, m, m}; };
    const auto rows = hpnc::scaling_table({2, 4, 8}, {st(8.0), st(4.0), st(4.0)});
    CHECK(rows.size() == 3 && rows[2].threads == 8 && rows[2].time.min == 4.0);
    CHECK(rows[0].speedup == 1.0 && rows[0].efficiency == 1.0);
    CHECK(rows[1].speedup == 2.0 && rows[1].efficiency == 1.0);
    CHECK(rows[2].speedup == 2.0 && rows[2].efficiency == 0.5);
    for (int k = 0; k < 2; ++k) {
        bool threw = false;
        try { hpnc::scaling_table(k ? std::vector<int>{1} : std::vector<int>{}, {}); }
        catch (const std::invalid_argument&) { threw = true; }
        CHECK(threw);
    }
}

TEST(scaling_sets_and_restores_thread_count) {
#ifdef _OPENMP
    const int before = omp_get_max_threads();
    std::vector<int> seen;
    const auto rows = hpnc::strong_scaling({1, 3}, [&] { seen.push_back(omp_get_max_threads()); }, 2, 1);
    CHECK(seen == (std::vector<int>{1, 1, 1, 3, 3, 3}));
    CHECK(rows.size() == 2 && rows[1].threads == 3 && rows[1].time.reps == 2);
    CHECK(omp_get_max_threads() == before);
#else
    int calls = 0;
    CHECK(hpnc::strong_scaling({1}, [&] { ++calls; }, 2, 0).size() == 1 && calls == 2);
    bool threw = false;
    try { hpnc::ThreadCount guard(2); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);
#endif
    bool threw0 = false;
    try { hpnc::ThreadCount guard(0); } catch (const std::invalid_argument&) { threw0 = true; }
    CHECK(threw0);
}
