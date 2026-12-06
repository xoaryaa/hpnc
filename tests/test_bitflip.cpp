#include "test.hpp"
#include "hpnc/bitflip.hpp"
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>

using hpnc::flip_bit;

static bool same_bits(double a, double b) { return std::memcmp(&a, &b, sizeof a) == 0; }
template <class F> static bool throws_invalid(F f) {
    try { f(); } catch (const std::invalid_argument&) { return true; }
    return false;
}

TEST(flip_bit_known_values) {
    CHECK(flip_bit(1.0, 63) == -1.0);                      // sign
    CHECK(flip_bit(1.0, 52) == 0.5);                       // lowest exponent bit: 0x3ff -> 0x3fe
    CHECK(std::isinf(flip_bit(1.0, 62)));                  // exponent 0x3ff -> 0x7ff, fraction 0
    CHECK(flip_bit(2.0, 62) == 0.0);                       // exponent 0x400 -> 0x000
    CHECK(flip_bit(1.0, 51) == 1.5);                       // leading fraction bit
    CHECK(flip_bit(1.0, 0) == std::nextafter(1.0, 2.0));   // last fraction bit = one ulp
    CHECK(flip_bit(0.0, 0) == std::numeric_limits<double>::denorm_min());
    CHECK(std::signbit(flip_bit(0.0, 63)));
}

TEST(flip_bit_is_an_involution_and_checks_range) {
    for (double x : {0.0, -0.0, 1.0, -3.25, 1e-310, 6.02e23, std::numeric_limits<double>::max()})
        for (int b = 0; b < 64; ++b)
            CHECK(!same_bits(flip_bit(x, b), x) && same_bits(flip_bit(flip_bit(x, b), b), x));
    CHECK(throws_invalid([] { flip_bit(1.0, -1); }));
    CHECK(throws_invalid([] { flip_bit(1.0, 64); }));
    CHECK(std::string(hpnc::bit_field(51)) == "mantissa" && std::string(hpnc::bit_field(52)) == "exponent");
    CHECK(std::string(hpnc::bit_field(62)) == "exponent" && std::string(hpnc::bit_field(63)) == "sign");
}

TEST(inject_location_round_trip) {
    using L = hpnc::InjectLocation;
    for (L w : {L::None, L::Q, L::P, L::R, L::X}) CHECK(hpnc::parse_location(hpnc::to_string(w)) == w);
    for (const char* s : {"", "Q", "b", "qq"}) CHECK(throws_invalid([s] { hpnc::parse_location(s); }));
}

TEST(injection_config_validation_and_index) {
    hpnc::InjectionConfig c;
    hpnc::validate(c);
    c.bit = 64;
    CHECK(throws_invalid([&] { hpnc::validate(c); }));
    c.bit = 0, c.iteration = -1;
    CHECK(throws_invalid([&] { hpnc::validate(c); }));

    c.index = 7;
    CHECK(hpnc::injection_index(c, 8) == 7);
    CHECK(throws_invalid([&] { hpnc::injection_index(c, 7); }));

    c.index = -1;
    int distinct = 0;
    std::size_t first = 0;
    for (std::uint64_t s = 0; s < 50; ++s) {
        c.seed = s;
        const std::size_t k = hpnc::injection_index(c, 1000);
        CHECK(k < 1000 && k == hpnc::injection_index(c, 1000));
        if (s == 0) first = k; else distinct += k != first;
    }
    CHECK(distinct > 40);
    CHECK(throws_invalid([&] { hpnc::injection_index(c, 0); }));
}
