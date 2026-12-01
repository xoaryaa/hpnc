#include "test.hpp"
#include "hpnc/poisson.hpp"
#include <stdexcept>
#include <vector>

using Dense = std::vector<std::vector<double>>;

static Dense to_dense(const hpnc::CsrMatrix& A) {
    Dense D(A.nrows, std::vector<double>(A.ncols, 0.0));
    for (int i = 0; i < A.nrows; ++i)
        for (int k = A.row_ptr[i]; k < A.row_ptr[i + 1]; ++k) D[i][A.col_idx[k]] = A.vals[k];
    return D;
}

TEST(poisson2d_n1_and_n2_exact) {
    CHECK(to_dense(hpnc::poisson2d(1)) == Dense{{4}});
    const Dense want{{4, -1, -1, 0}, {-1, 4, 0, -1}, {-1, 0, 4, -1}, {0, -1, -1, 4}};
    CHECK(to_dense(hpnc::poisson2d(2)) == want);
}

TEST(poisson2d_structure) {
    for (int n = 1; n <= 7; ++n) {
        const auto A = hpnc::poisson2d(n);
        hpnc::validate(A);
        CHECK(A.nrows == n * n && A.ncols == n * n);
        CHECK(A.nnz() == 5 * n * n - 4 * n);
        const Dense D = to_dense(A);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                const int k = i * n + j;
                const int deg = (j > 0) + (j < n - 1) + (i > 0) + (i < n - 1);
                CHECK(A.row_ptr[k + 1] - A.row_ptr[k] == 1 + deg);  // no stray entries
                CHECK(D[k][k] == 4.0);
                if (j > 0) CHECK(D[k][k - 1] == -1.0);
                if (j < n - 1) CHECK(D[k][k + 1] == -1.0);
                if (i > 0) CHECK(D[k][k - n] == -1.0);
                if (i < n - 1) CHECK(D[k][k + n] == -1.0);
                for (int m = 0; m < n * n; ++m) CHECK(D[k][m] == D[m][k]);  // symmetric
            }
    }
}

TEST(poisson2d_rejects_bad_size) {
    for (int n : {0, -3}) {
        bool threw = false;
        try { hpnc::poisson2d(n); } catch (const std::invalid_argument&) { threw = true; }
        CHECK(threw);
    }
}
