#include "hpnc/bitflip.hpp"
#include <cstring>
#include <stdexcept>

namespace hpnc {
static_assert(sizeof(double) == sizeof(std::uint64_t), "flip_bit assumes 64-bit doubles");

static void check_bit(int bit) {
    if (bit < 0 || bit > 63) throw std::invalid_argument("bit must be in 0..63, got " + std::to_string(bit));
}

double flip_bit(double x, int bit) {
    check_bit(bit);
    std::uint64_t u;
    std::memcpy(&u, &x, sizeof u);
    u ^= std::uint64_t{1} << bit;
    std::memcpy(&x, &u, sizeof x);
    return x;
}

const char* bit_field(int bit) {
    check_bit(bit);
    return bit == 63 ? "sign" : bit >= 52 ? "exponent" : "mantissa";
}

const char* to_string(InjectLocation where) {
    switch (where) {
        case InjectLocation::None: return "none";
        case InjectLocation::Q: return "q";
        case InjectLocation::P: return "p";
        case InjectLocation::R: return "r";
        case InjectLocation::X: return "x";
    }
    return "?";
}

InjectLocation parse_location(const std::string& s) {
    for (auto w : {InjectLocation::None, InjectLocation::Q, InjectLocation::P, InjectLocation::R, InjectLocation::X})
        if (s == to_string(w)) return w;
    throw std::invalid_argument("unknown injection location: '" + s + "' (expected none, q, p, r or x)");
}

void validate(const InjectionConfig& cfg) {
    if (cfg.iteration < 0) throw std::invalid_argument("injection iteration must be >= 0");
    check_bit(cfg.bit);
}

static std::uint64_t splitmix64(std::uint64_t z) {
    z += 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

std::size_t injection_index(const InjectionConfig& cfg, std::size_t n) {
    if (n == 0) throw std::invalid_argument("injection_index: empty vector");
    if (cfg.index >= 0) {
        if (static_cast<unsigned long long>(cfg.index) >= n)
            throw std::invalid_argument("injection index " + std::to_string(cfg.index) + " out of range");
        return static_cast<std::size_t>(cfg.index);
    }
    // The modulo bias is below n / 2^64, negligible for any vector that fits in memory.
    return static_cast<std::size_t>(splitmix64(cfg.seed) % n);
}
}  // namespace hpnc
