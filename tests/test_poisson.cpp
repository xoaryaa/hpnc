#include "test.hpp"
#include "dense.hpp"
#include "hpnc/poisson.hpp"
#include <cmath>
#include <stdexcept>
#include <vector>

using test::Dense;
using test::to_dense;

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

// The discrete sine modes v(i, j) = sin((i+1) p pi h) sin((j+1) q pi h) are the
// eigenvectors of the 5-point Laplacian, with eigenvalue
// 4 sin^2(p pi h / 2) + 4 sin^2(q pi h / 2) (docs/notes/poisson2d.md). A wrong
// neighbour or a missing boundary term breaks this for some mode.
TEST(poisson2d_sine_modes_are_eigenvectors) {
    const double pi = std::acos(-1.0);
    for (int n : {1, 2, 3, 5, 8}) {
        const Dense D = to_dense(hpnc::poisson2d(n));
        const double h = 1.0 / (n + 1);
        for (int p = 1; p <= n; ++p)
            for (int q = 1; q <= n; ++q) {
                std::vector<double> v(n * n);
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        v[i * n + j] = std::sin((i + 1) * p * pi * h) * std::sin((j + 1) * q * pi * h);
                const double sp = std::sin(p * pi * h / 2), sq = std::sin(q * pi * h / 2);
                const double lambda = 4 * sp * sp + 4 * sq * sq;
                const std::vector<double> Av = test::dense_matvec(D, v);
                for (int k = 0; k < n * n; ++k) CHECK_NEAR(Av[k], lambda * v[k], 1e-12);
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
