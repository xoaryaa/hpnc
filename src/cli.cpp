#include "hpnc/cli.hpp"
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

namespace hpnc {
static std::invalid_argument bad(const std::string& what, const std::string& s) {
    return std::invalid_argument("bad " + what + ": '" + s + "'");
}

long long parse_int(const std::string& s, const std::string& what) {
    if (s.empty() || std::isspace(static_cast<unsigned char>(s[0]))) throw bad(what, s);
    char* end = nullptr;
    errno = 0;
    const long long v = std::strtoll(s.c_str(), &end, 10);
    if (*end != '\0' || errno == ERANGE) throw bad(what, s);
    return v;
}

double parse_double(const std::string& s, const std::string& what) {
    if (s.empty() || std::isspace(static_cast<unsigned char>(s[0]))) throw bad(what, s);
    char* end = nullptr;
    errno = 0;
    const double v = std::strtod(s.c_str(), &end);
    if (*end != '\0' || errno == ERANGE || !std::isfinite(v)) throw bad(what, s);
    return v;
}

Options::Options(int argc, const char* const* argv, int first, const std::vector<std::string>& allowed)
    : allowed_(allowed) {
    for (int i = first; i < argc; ++i) {
        const std::string a = argv[i];
        if (a.size() < 3 || a.compare(0, 2, "--") != 0) throw std::invalid_argument("unexpected argument: '" + a + "'");
        const auto eq = a.find('=');
        const std::string name = a.substr(2, eq == std::string::npos ? std::string::npos : eq - 2);
        if (std::find(allowed_.begin(), allowed_.end(), name) == allowed_.end())
            throw std::invalid_argument("unknown option: --" + name);
        if (values_.count(name)) throw std::invalid_argument("option given twice: --" + name);
        if (eq != std::string::npos) {
            values_[name] = a.substr(eq + 1);
        } else {
            if (i + 1 >= argc || std::string(argv[i + 1]).compare(0, 2, "--") == 0)
                throw std::invalid_argument("missing value for --" + name);
            values_[name] = argv[++i];
        }
    }
}

const std::string* Options::find(const std::string& name) const {
    if (std::find(allowed_.begin(), allowed_.end(), name) == allowed_.end())
        throw std::logic_error("option not declared: --" + name);
    const auto it = values_.find(name);
    return it == values_.end() ? nullptr : &it->second;
}

bool Options::has(const std::string& name) const { return find(name) != nullptr; }

std::string Options::get(const std::string& name, const std::string& def) const {
    const std::string* v = find(name);
    return v ? *v : def;
}

long long Options::get_int(const std::string& name, long long def, long long lo, long long hi) const {
    const std::string* v = find(name);
    if (!v) return def;
    const long long x = parse_int(*v, "--" + name);
    if (x < lo || x > hi)
        throw std::invalid_argument("--" + name + " must be in [" + std::to_string(lo) + ", " + std::to_string(hi) + "]");
    return x;
}

double Options::get_double(const std::string& name, double def, double lo, double hi) const {
    const std::string* v = find(name);
    if (!v) return def;
    const double x = parse_double(*v, "--" + name);
    if (x < lo || x > hi) throw std::invalid_argument("--" + name + " out of range: '" + *v + "'");
    return x;
}
}  // namespace hpnc
