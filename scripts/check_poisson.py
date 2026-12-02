#!/usr/bin/env python3
"""Cross-check a Matrix Market file against scipy's 5-point Laplacian.

    hpnc poisson-mtx 8 /tmp/A.mtx && python3 scripts/check_poisson.py /tmp/A.mtx 8

The reference is kron(I, T) + kron(T, I) with T = tridiag(-1, 2, -1) of size n,
which matches the ordering k = i*n + j used by poisson2d. Prints the first
mismatching entries and exits 1 if the matrices differ.
"""
import sys
import warnings

import scipy.io
import scipy.sparse as sp


def reference(n):
    T = sp.diags([-1.0, 2.0, -1.0], [-1, 0, 1], shape=(n, n))
    I = sp.identity(n)
    R = (sp.kron(I, T) + sp.kron(T, I)).tocsr()
    R.eliminate_zeros()  # kron of DIA matrices stores explicit zeros
    return R


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: check_poisson.py FILE.mtx N")
    path, n = sys.argv[1], int(sys.argv[2])
    with warnings.catch_warnings():  # scipy >= 1.18 warns about sparse-array defaults
        warnings.simplefilter("ignore", DeprecationWarning)
        A = sp.csr_matrix(scipy.io.mmread(path))
    R = reference(n)
    if A.shape != R.shape:
        print(f"FAIL shape {A.shape}, expected {R.shape}")
        return 1
    D = (A - R).tocoo()
    D.eliminate_zeros()
    if D.nnz == 0 and A.nnz == R.nnz:
        print(f"OK   {path}: {A.shape[0]}x{A.shape[1]}, nnz {A.nnz}, matches scipy")
        return 0
    print(f"FAIL nnz {A.nnz} (expected {R.nnz}), {D.nnz} entries differ")
    for i, j in list(zip(D.row, D.col))[:10]:
        print(f"  ({i}, {j}): got {A[i, j]:g}, expected {R[i, j]:g}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
