#include "hpnc/csr.hpp"
#include <stdexcept>
#include <string>

namespace hpnc {
static void bad(const std::string& msg) { throw std::invalid_argument("CsrMatrix: " + msg); }

void validate(const CsrMatrix& A) {
    if (A.nrows < 0 || A.ncols < 0) bad("negative dimension");
    if (A.row_ptr.size() != static_cast<size_t>(A.nrows) + 1) bad("row_ptr size != nrows + 1");
    if (A.vals.size() != A.col_idx.size()) bad("vals and col_idx sizes differ");
    if (A.row_ptr.front() != 0) bad("row_ptr[0] != 0");
    if (A.row_ptr.back() != A.nnz()) bad("row_ptr[nrows] != nnz");
    for (int i = 0; i < A.nrows; ++i)
        if (A.row_ptr[i] > A.row_ptr[i + 1]) bad("row_ptr decreases at row " + std::to_string(i));
    for (int i = 0; i < A.nrows; ++i) {
        for (int k = A.row_ptr[i]; k < A.row_ptr[i + 1]; ++k) {
            const int j = A.col_idx[k];
            if (j < 0 || j >= A.ncols) bad("column out of range in row " + std::to_string(i));
            if (k > A.row_ptr[i] && j <= A.col_idx[k - 1])
                bad("columns not strictly increasing in row " + std::to_string(i));
        }
    }
}
}  // namespace hpnc
