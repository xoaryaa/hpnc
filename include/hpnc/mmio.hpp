#pragma once
#include "hpnc/csr.hpp"
#include <iosfwd>
#include <string>

namespace hpnc {
// Writes A in Matrix Market "coordinate real general" format: a header line, then
// "nrows ncols nnz", then one "i j value" line per stored entry in row-major order
// with 1-based indices. Values use 17 significant digits, so they read back exactly
// (e.g. with scipy.io.mmread). Validates A first (std::invalid_argument).
void write_matrix_market(std::ostream& os, const CsrMatrix& A);

// Same, to a file. Throws std::runtime_error if the file cannot be written.
void write_matrix_market(const std::string& path, const CsrMatrix& A);
}  // namespace hpnc
