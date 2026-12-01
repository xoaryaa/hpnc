#include "test.hpp"
#include "hpnc/csr.hpp"
#include <stdexcept>

static bool rejects(const hpnc::CsrMatrix& A) {
    try { hpnc::validate(A); } catch (const std::invalid_argument&) { return true; }
    return false;
}

// [2 -1 0; -1 2 -1; 0 -1 2]
static hpnc::CsrMatrix tridiag3() {
    return {3, 3, {0, 2, 5, 7}, {0, 1, 0, 1, 2, 1, 2}, {2, -1, -1, 2, -1, -1, 2}};
}

TEST(csr_valid_matrices_pass) {
    hpnc::validate(tridiag3());
    hpnc::validate(hpnc::CsrMatrix{});                       // 0 x 0
    hpnc::validate(hpnc::CsrMatrix{2, 3, {0, 0, 0}, {}, {}});  // all-zero 2 x 3
    CHECK(tridiag3().nnz() == 7);
}

TEST(csr_rejects_bad_structure) {
    auto A = tridiag3(); A.row_ptr.pop_back();     CHECK(rejects(A));
    A = tridiag3(); A.vals.pop_back();             CHECK(rejects(A));
    A = tridiag3(); A.row_ptr[0] = 1;              CHECK(rejects(A));
    A = tridiag3(); A.row_ptr[3] = 6;              CHECK(rejects(A));
    A = tridiag3(); A.row_ptr[1] = 6;              CHECK(rejects(A));  // decreasing
    A = tridiag3(); A.row_ptr[1] = 9;              CHECK(rejects(A));  // overshoots nnz
    A = tridiag3(); A.col_idx[4] = 3;              CHECK(rejects(A));  // out of range
    A = tridiag3(); A.col_idx[0] = -1;             CHECK(rejects(A));
    A = tridiag3(); A.col_idx[3] = 0;              CHECK(rejects(A));  // duplicate column
    A = tridiag3(); A.col_idx[2] = 1; A.col_idx[3] = 0; CHECK(rejects(A));  // unsorted
    A = tridiag3(); A.nrows = -1;                  CHECK(rejects(A));
}
