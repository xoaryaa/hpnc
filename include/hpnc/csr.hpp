#pragma once
#include <vector>

namespace hpnc {
// Sparse matrix in compressed sparse row (CSR) form: the entries of row i are
// vals[k] at column col_idx[k] for k in [row_ptr[i], row_ptr[i+1]).
struct CsrMatrix {
    int nrows = 0, ncols = 0;
    std::vector<int> row_ptr{0};  // size nrows + 1
    std::vector<int> col_idx;     // size nnz, strictly increasing within a row
    std::vector<double> vals;     // size nnz
    int nnz() const { return static_cast<int>(col_idx.size()); }
};

// Throws std::invalid_argument naming the first inconsistency found.
void validate(const CsrMatrix& A);
}  // namespace hpnc
