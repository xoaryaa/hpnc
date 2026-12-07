#pragma once
#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

namespace hpnc {
// Shortest decimal form of x that reads back to the same double (tries 15, 16
// and 17 significant digits), so results written to CSV lose no precision.
// Non-finite values are written as "nan", "inf" and "-inf", which numpy and
// pandas parse; "-nan" and the like never appear.
std::string csv_num(double x);

// s as one CSV field (RFC 4180): quoted, with inner quotes doubled, if it
// contains a comma, a double quote, CR or LF; unchanged otherwise.
std::string csv_field(const std::string& s);

// Writes a header line on construction, then one line per row(). Every row
// must have as many cells as the header has columns; cells are passed through
// csv_field. Throws std::invalid_argument for an empty header, an empty or
// duplicate column name, or a row of the wrong length.
class CsvWriter {
public:
    CsvWriter(std::ostream& out, const std::vector<std::string>& columns);
    void row(const std::vector<std::string>& cells);
    std::size_t columns() const { return ncols_; }

private:
    void line(const std::vector<std::string>& cells);
    std::ostream& out_;
    std::size_t ncols_;
};
}  // namespace hpnc
