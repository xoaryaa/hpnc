#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace hpnc {
// Returns x with one bit of its IEEE-754 binary64 representation inverted.
// Bits are numbered from the least significant: 0-51 mantissa (fraction),
// 52-62 exponent, 63 sign. Throws std::invalid_argument unless 0 <= bit <= 63.
double flip_bit(double x, int bit);

// "mantissa", "exponent" or "sign" for a bit position as above.
const char* bit_field(int bit);

// Which quantity of a CG iteration a fault corrupts: the SpMV result q = A p,
// the search direction p, the residual r or the iterate x. None disables injection.
enum class InjectLocation { None, Q, P, R, X };
const char* to_string(InjectLocation where);           // "none", "q", "p", "r", "x"
InjectLocation parse_location(const std::string& s);   // inverse of to_string; throws on anything else

// One single-bit fault: flip `bit` of entry `index` of the vector `where` in
// CG iteration `iteration` (counted from 0). A negative index means the entry
// is drawn from `seed`, so a sweep over seeds samples different entries.
struct InjectionConfig {
    InjectLocation where = InjectLocation::None;
    int iteration = 0;
    int bit = 0;
    long long index = -1;
    std::uint64_t seed = 0;
};

// Throws std::invalid_argument if iteration < 0 or bit is outside 0..63.
void validate(const InjectionConfig& cfg);

// Entry to corrupt in a vector of length n: cfg.index if it is >= 0 (must be < n),
// otherwise a value in [0, n) that depends only on cfg.seed and n (splitmix64,
// so the same seed picks the same entry on every platform and compiler).
// Throws std::invalid_argument if n == 0 or cfg.index >= n.
std::size_t injection_index(const InjectionConfig& cfg, std::size_t n);
}  // namespace hpnc
