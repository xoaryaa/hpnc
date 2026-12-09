#include "test.hpp"
#include "hpnc/cli.hpp"
#include <stdexcept>
#include <string>
#include <vector>

template <class F>
static bool throws_invalid(F&& f) {
    try { f(); } catch (const std::invalid_argument&) { return true; }
    return false;
}

TEST(cli_parse_int_and_double) {
    CHECK(hpnc::parse_int("42", "n") == 42 && hpnc::parse_int("-7", "n") == -7);
    CHECK(hpnc::parse_double("1e-8", "tol") == 1e-8 && hpnc::parse_double("0.5", "x") == 0.5);
    for (const char* s : {"", " 1", "1x", "1.5", "99999999999999999999"})
        CHECK(throws_invalid([&] { hpnc::parse_int(s, "n"); }));
    for (const char* s : {"", " 1", "1e-8x", "inf", "nan", "1e999", "1e-400"})
        CHECK(throws_invalid([&] { hpnc::parse_double(s, "tol"); }));
}

TEST(cli_options_both_forms_and_defaults) {
    const char* argv[] = {"hpnc", "bench", "--n", "64", "--tol=1e-10", "--out", "r.csv"};
    const hpnc::Options o(7, argv, 2, {"n", "tol", "out", "threads"});
    CHECK(o.has("n") && !o.has("threads"));
    CHECK(o.get_int("n", 32, 1, 1000) == 64);
    CHECK(o.get_double("tol", 1e-8, 0, 1) == 1e-10);
    CHECK(o.get("out", "-") == "r.csv");
    CHECK(o.get_int("threads", 4, 1, 256) == 4);
    CHECK(throws_invalid([&] { o.get_int("n", 32, 1, 10); }));
    CHECK(throws_invalid([&] { o.get_double("tol", 1e-8, 1e-6, 1); }));
    bool logic = false;
    try { o.has("nope"); } catch (const std::logic_error&) { logic = true; }
    CHECK(logic);
}

TEST(cli_options_reject_bad_command_lines) {
    const std::vector<std::string> allowed = {"n", "tol"};
    const std::vector<std::vector<const char*>> bad = {
        {"x", "64"},                 // positional
        {"x", "--m", "1"},           // unknown
        {"x", "--n", "1", "--n=2"},  // repeated
        {"x", "--n"},                // missing value at end
        {"x", "--n", "--tol", "1"},  // missing value before next option
        {"x", "--"},                 // bare dashes
    };
    for (const auto& a : bad)
        CHECK(throws_invalid([&] { hpnc::Options(static_cast<int>(a.size()), a.data(), 1, allowed); }));
    const char* neg[] = {"x", "--tol", "-1"};
    CHECK(hpnc::Options(3, neg, 1, allowed).get_double("tol", 0, -2, 2) == -1.0);
    const char* empty[] = {"x", "--n="};
    CHECK(throws_invalid([&] { hpnc::Options(2, empty, 1, allowed).get_int("n", 1, 1, 9); }));
}
