#pragma once
// Dense reference helpers for tests: small matrices are expanded to dense form
// so sparse results can be compared entry by entry or against a plain matvec.
#include "hpnc/csr.hpp"
#include <cstddef>
#include <vector>

namespace test {
using Dense = std::vector<std::vector<double>>;

inline Dense to_dense(const hpnc::CsrMatrix& A) {
    Dense D(A.nrows, std::vector<double>(A.ncols, 0.0));
    for (int i = 0; i < A.nrows; ++i)
        for (int k = A.row_ptr[i]; k < A.row_ptr[i + 1]; ++k) D[i][A.col_idx[k]] = A.vals[k];
    return D;
}

// y = D x, summing each row left to right.
inline std::vector<double> dense_matvec(const Dense& D, const std::vector<double>& x) {
    std::vector<double> y(D.size(), 0.0);
    for (std::size_t i = 0; i < D.size(); ++i)
        for (std::size_t j = 0; j < D[i].size(); ++j) y[i] += D[i][j] * x[j];
    return y;
}
}  // namespace test
