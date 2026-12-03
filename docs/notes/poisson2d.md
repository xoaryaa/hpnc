# The 5-point Laplacian

Notes on the matrix built by `poisson2d(n)` (see `include/hpnc/poisson.hpp`).

## Discretization

Solve −(u_xx + u_yy) = f on the unit square with u = 0 on the boundary. Use an
(n+2)×(n+2) grid with spacing h = 1/(n+1); the n×n interior points
(x_j, y_i) = ((j+1)h, (i+1)h), for i, j = 0, …, n−1, are the unknowns. The central
difference for each second derivative gives

    (4u_{i,j} − u_{i,j−1} − u_{i,j+1} − u_{i−1,j} − u_{i+1,j}) / h² = f_{i,j}.

Multiplying by h² gives integer entries: 4 on the diagonal and −1 for each neighbour.
A neighbour that lies on the boundary has u = 0, so its term simply drops out; that
is why boundary rows have fewer than five entries. The linear system is then
A u = h² f.

## Ordering and structure

With the row-major index k = i·n + j:

- left/right neighbours (j∓1) are k∓1,
- down/up neighbours (i∓1) are k∓n.

So within row k the column indices in increasing order are k−n, k−1, k, k+1, k+n
(skipping any that fall outside the grid). CSR requires columns strictly increasing
within a row (`validate` checks this), so this is the order the entries must appear in.
Note that k+1 is *not* a neighbour when j = n−1, even though k+1 < n² — it is the
first point of the next grid row.

Number of nonzeros: n² diagonal entries, plus two entries for each pair of
horizontal neighbours (n(n−1) pairs) and each pair of vertical neighbours (n(n−1)
pairs), so nnz = n² + 4n(n−1) = 5n² − 4n.

A is symmetric (the stencil is), and it is block tridiagonal: n diagonal blocks
T = tridiag(−1, 4, −1) of size n×n, with −I in the off-diagonal blocks.

## Spectrum

A is symmetric positive definite, which is what CG needs. Its eigenvalues are

    λ_{p,q} = 4 sin²(pπh/2) + 4 sin²(qπh/2),   p, q = 1, …, n,

so λ_min = 8 sin²(πh/2), λ_max = 8 cos²(πh/2), and the condition number is

    κ(A) = cot²(πh/2) ≈ 4 / (π² h²) ≈ 0.41 (n+1)².

The standard CG bound says the error drops by a factor of about
(√κ − 1)/(√κ + 1) per iteration, so the iteration count to a fixed tolerance should
grow roughly linearly in n (√κ ≈ 0.64 (n+1)). Doubling n should roughly double the
iterations; that is one thing to look for in the convergence plots.

Small cases, checked against dense eigenvalues from numpy:

| n | nnz | λ_min | λ_max | κ |
|---|-----|-------|-------|---|
| 2 | 12  | 2     | 6     | 3 |
| 3 | 33  | 4 − 2√2 ≈ 1.1716 | 4 + 2√2 ≈ 6.8284 | 5.8284 |
| 8 | 288 | 0.24123 | 7.75877 | 32.163 |

## Hand check for n = 2

The 2×2 grid has unknowns k = 0, 1 (bottom row) and 2, 3 (top row). Every point
has exactly two neighbours, so each row has three entries:

    [ 4 −1 −1  0 ]
    [−1  4  0 −1 ]
    [−1  0  4 −1 ]
    [ 0 −1 −1  4 ]

This is the matrix in the `poisson2d_n1_and_n2_exact` test.
