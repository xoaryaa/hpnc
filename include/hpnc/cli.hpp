#pragma once
#include <map>
#include <string>
#include <vector>

namespace hpnc {
// Whole-string base-10 integer / finite double. Leading spaces, trailing
// characters, overflow and (for doubles) inf, nan and underflow to a value
// strtod flags as out of range are rejected with std::invalid_argument, whose
// message names `what`.
long long parse_int(const std::string& s, const std::string& what);
double parse_double(const std::string& s, const std::string& what);

// Command-line options of the form --name VALUE or --name=VALUE, for the
// hpnc subcommands. Only the names in `allowed` (without dashes) are
// accepted, each at most once.
class Options {
public:
    // Parses argv[first], ..., argv[argc-1]. Throws std::invalid_argument for
    // a positional argument, an unknown or repeated option, or a missing value
    // (end of argv, or a next argument that starts with "--").
    Options(int argc, const char* const* argv, int first, const std::vector<std::string>& allowed);

    bool has(const std::string& name) const;
    std::string get(const std::string& name, const std::string& def) const;
    // The value, or def if the option is absent; throws std::invalid_argument
    // if the value does not parse or lies outside [lo, hi].
    long long get_int(const std::string& name, long long def, long long lo, long long hi) const;
    double get_double(const std::string& name, double def, double lo, double hi) const;

private:
    const std::string* find(const std::string& name) const;  // logic_error if not allowed
    std::vector<std::string> allowed_;
    std::map<std::string, std::string> values_;
};
}  // namespace hpnc
