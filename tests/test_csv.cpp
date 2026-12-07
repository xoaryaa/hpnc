#include "test.hpp"
#include "hpnc/csv.hpp"
#include <cstdlib>
#include <limits>
#include <sstream>
#include <stdexcept>

using hpnc::csv_num;

template <class F> static bool throws_invalid(F f) {
    try { f(); } catch (const std::invalid_argument&) { return true; }
    return false;
}

TEST(csv_num_is_short_and_round_trips) {
    CHECK(csv_num(0.1) == "0.1");
    CHECK(csv_num(1.0) == "1");
    CHECK(csv_num(-2.5e-12) == "-2.5e-12");
    CHECK(csv_num(1.0 / 3.0) == "0.3333333333333333");   // needs 16 digits
    CHECK(csv_num(-0.0) == "-0");
    const double lim = std::numeric_limits<double>::max();
    for (double x : {0.1 + 0.2, 1.0 / 3.0, 1e-310, lim, -lim, 6.02214076e23, 1.0 + 1e-15})
        CHECK(std::strtod(csv_num(x).c_str(), nullptr) == x);
}

TEST(csv_num_non_finite) {
    const double inf = std::numeric_limits<double>::infinity();
    CHECK(csv_num(std::numeric_limits<double>::quiet_NaN()) == "nan");
    CHECK(csv_num(-std::numeric_limits<double>::quiet_NaN()) == "nan");
    CHECK(csv_num(inf) == "inf");
    CHECK(csv_num(-inf) == "-inf");
}

TEST(csv_field_quotes_only_when_needed) {
    CHECK(hpnc::csv_field("plain") == "plain");
    CHECK(hpnc::csv_field("") == "");
    CHECK(hpnc::csv_field("a,b") == "\"a,b\"");
    CHECK(hpnc::csv_field("say \"hi\"") == "\"say \"\"hi\"\"\"");
    CHECK(hpnc::csv_field("two\nlines") == "\"two\nlines\"");
}

TEST(csv_writer_header_rows_and_errors) {
    std::ostringstream out;
    hpnc::CsvWriter w(out, {"n", "relres", "note"});
    CHECK(w.columns() == 3);
    w.row({"64", csv_num(1e-8), "ok"});
    w.row({"128", csv_num(0.5), "x, y"});
    CHECK(out.str() == "n,relres,note\n64,1e-08,ok\n128,0.5,\"x, y\"\n");
    CHECK(throws_invalid([&] { w.row({"1", "2"}); }));
    CHECK(throws_invalid([&] { w.row({"1", "2", "3", "4"}); }));
    std::ostringstream o2;
    CHECK(throws_invalid([&] { hpnc::CsvWriter(o2, {}); }));
    CHECK(throws_invalid([&] { hpnc::CsvWriter(o2, {"a", ""}); }));
    CHECK(throws_invalid([&] { hpnc::CsvWriter(o2, {"a", "b", "a"}); }));
}
