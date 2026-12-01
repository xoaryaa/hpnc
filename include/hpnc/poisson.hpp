#pragma once
#include "hpnc/csr.hpp"

namespace hpnc {
// 5-point finite-difference Laplacian -(u_xx + u_yy) on an n x n grid of interior
// points of the unit square with homogeneous Dirichlet boundary, scaled by h^2
// where h = 1/(n+1): 4 on the diagonal, -1 for each of the up to four grid
// neighbours. Unknown (i, j), row i and column j counted from 0, has index
// k = i*n + j, so the matrix is n^2 x n^2 with 5n^2 - 4n nonzeros.
// Throws std::invalid_argument if n < 1.
CsrMatrix poisson2d(int n);
}  // namespace hpnc
