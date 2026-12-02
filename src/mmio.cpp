#include "hpnc/mmio.hpp"
#include <cstdio>
#include <fstream>
#include <ostream>
#include <stdexcept>

namespace hpnc {
void write_matrix_market(std::ostream& os, const CsrMatrix& A) {
    validate(A);
    os << "%%MatrixMarket matrix coordinate real general\n";
    os << A.nrows << ' ' << A.ncols << ' ' << A.nnz() << '\n';
    char buf[32];
    for (int i = 0; i < A.nrows; ++i)
        for (int k = A.row_ptr[i]; k < A.row_ptr[i + 1]; ++k) {
            std::snprintf(buf, sizeof buf, "%.17g", A.vals[k]);
            os << i + 1 << ' ' << A.col_idx[k] + 1 << ' ' << buf << '\n';
        }
}

void write_matrix_market(const std::string& path, const CsrMatrix& A) {
    std::ofstream f(path);
    if (!f) throw std::runtime_error("write_matrix_market: cannot open " + path);
    write_matrix_market(f, A);
    f.close();
    if (!f) throw std::runtime_error("write_matrix_market: write failed for " + path);
}
}  // namespace hpnc
