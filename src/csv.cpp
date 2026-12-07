#include "hpnc/csv.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <stdexcept>

namespace hpnc {
std::string csv_num(double x) {
    if (std::isnan(x)) return "nan";
    if (std::isinf(x)) return x > 0 ? "inf" : "-inf";
    char buf[32];
    for (int digits = 15; digits <= 17; ++digits) {
        std::snprintf(buf, sizeof buf, "%.*g", digits, x);
        if (std::strtod(buf, nullptr) == x) break;
    }
    return buf;
}

std::string csv_field(const std::string& s) {
    if (s.find_first_of(",\"\r\n") == std::string::npos) return s;
    std::string q = "\"";
    for (char c : s) {
        if (c == '"') q += '"';
        q += c;
    }
    return q + '"';
}

CsvWriter::CsvWriter(std::ostream& out, const std::vector<std::string>& columns)
    : out_(out), ncols_(columns.size()) {
    if (columns.empty()) throw std::invalid_argument("CsvWriter: header has no columns");
    std::set<std::string> seen;
    for (const auto& c : columns) {
        if (c.empty()) throw std::invalid_argument("CsvWriter: empty column name");
        if (!seen.insert(c).second) throw std::invalid_argument("CsvWriter: duplicate column " + c);
    }
    line(columns);
}

void CsvWriter::row(const std::vector<std::string>& cells) {
    if (cells.size() != ncols_)
        throw std::invalid_argument("CsvWriter: row has " + std::to_string(cells.size()) + " cells, header has " +
                                    std::to_string(ncols_));
    line(cells);
}

void CsvWriter::line(const std::vector<std::string>& cells) {
    for (std::size_t i = 0; i < cells.size(); ++i) out_ << (i ? "," : "") << csv_field(cells[i]);
    out_ << '\n';
}
}  // namespace hpnc
