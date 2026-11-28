# Roadmap

Sparse conjugate gradient (CG) for the 2D Poisson equation in C++17 with OpenMP,
then a study of CG under silent data corruption (bit flips in SpMV and in CG's vectors).

**Owners.** `[Arya]` items are the numerics and are written by Arya only.
`[Claude]` items are build setup, tests, harnesses, plots and docs.
An item can start once everything it lists under "needs" is checked.
Tests for an `[Arya]` item are written by Claude *before* the item, so they define the task.

## Phase 1: serial foundations

- [ ] C1 `[Claude]` Repo skeleton: README (goal, plan, build steps), Makefile (`make`, `make test`, `make clean`, `OMP=0/1`), `include/`, `src/`, `tests/`, `.gitignore`.
- [ ] C2 `[Claude]` Small test runner: `CHECK`/`CHECK_NEAR` macros, per-test pass/fail, and a TODO status for Arya functions that are still stubs (so `make test` stays green). Needs C1.
- [ ] C3 `[Claude]` `CsrMatrix` struct (`n`, `row_ptr`, `col_idx`, `vals`) and `csr_validate()`, with tests. Needs C2.
- [ ] C4 `[Claude]` Stub + tests for A1: size n², nnz = 5n² − 4n, symmetric, diagonal 4, row sums, sorted columns. Needs C3.
- [ ] A1 `[Arya]` `poisson2d(int n)` in `src/poisson.cpp`: CSR matrix of the 5-point Laplacian on an n×n interior grid (Dirichlet boundary). Needs C4.
- [ ] C5 `[Claude]` Matrix Market (`.mtx`) writer and `scripts/check_mtx.py` (scipy) for debugging. Needs C3.
- [ ] C6 `[Claude]` Stub + tests for A2: compare with a dense reference on random small matrices and on `poisson2d`. Needs C3.
- [ ] A2 `[Arya]` `spmv(const CsrMatrix&, const double* x, double* y)` in `src/spmv.cpp`, serial. Needs C6.
- [ ] C7 `[Claude]` Stubs + tests for A3. Needs C2.
- [ ] A3 `[Arya]` BLAS-1 in `src/vec.cpp`: `dot`, `axpy` (y ← a·x + y), `nrm2`. Needs C7.
- [ ] C8 `[Claude]` Stub + tests for A4: manufactured solution (pick x*, set b = A x*), residual history decreasing to tol, iteration count growing roughly like n for 2D Poisson. Needs C6, C7.
- [ ] A4 `[Arya]` `cg()` in `src/cg.cpp`: unpreconditioned CG, stops when ‖r‖/‖b‖ < tol or at maxit, returns iterations and residual history. Needs A2, A3, C8.
- [ ] C9 `[Claude]` `bench_cg` driver: CLI flags (n, tol, maxit, threads), timing, CSV to `results/`. Needs A4.
- [ ] C10 `[Claude]` `scripts/plot_convergence.py`: residual vs iteration for several n. Needs C9.

## Phase 2: performance

- [ ] C11 `[Claude]` Thread-scaling harness and plot (strong scaling of SpMV and full CG). Needs C9.
- [ ] A5 `[Arya]` OpenMP versions of SpMV and BLAS-1 (reductions for `dot`/`nrm2`), results unchanged within rounding. Needs C11.
- [ ] C12 `[Claude]` STREAM-style bandwidth microbenchmark (copy, triad). Needs C1.
- [ ] A6 `[Arya]` `docs/performance.md`: bytes and flops per CSR SpMV and per CG iteration, arithmetic intensity, and the roofline prediction for this machine. Needs C12.
- [ ] C13 `[Claude]` Roofline plot from A6's numbers and C12's bandwidth, with measured points. Needs A5, A6.
- [ ] C14 `[Claude]` Stub + tests for A7 (fewer or equal iterations than CG on the same problem; same solution). Needs A4.
- [ ] A7 `[Arya]` Jacobi-preconditioned CG (PCG). Needs C14.
- [ ] C15 `[Claude]` CG vs PCG comparison plot. Needs A7.

## Phase 3: fault injection (start only when Phases 1–2 are solid)

- [ ] C16 `[Claude]` `flip_bit(double&, int bit)` utility, injection config (location, iteration, bit, seed), tests. Needs A4.
- [ ] A8 `[Arya]` Injection hooks inside CG: flip one bit in one entry of the SpMV output q = A p, or of p, r or x, at a chosen iteration. Needs C16.
- [ ] C17 `[Claude]` Experiment runner: sweep bit 0–63 × iteration × location × seeds; classify each run as converged-correct, converged-late, silent wrong answer (recursive residual < tol but true ‖b − Ax‖/‖b‖ ≥ 10·tol), or not converged. Needs A8.
- [ ] C18 `[Claude]` Plots: outcome vs bit position (mantissa / exponent / sign) and vs iteration. Needs C17.
- [ ] A9 `[Arya]` Detector: every k iterations compute the true residual b − Ax, compare with the recursive r, and on mismatch restart from the last checkpoint. Needs C17.
- [ ] C19 `[Claude]` Overhead and detection-rate measurements for several k, with plot. Needs A9.
- [ ] A10 `[Arya]` `docs/findings.md`: what the experiments show, in Arya's words. Needs C18, C19.
- [ ] C20 `[Claude]` Final README: figures, how to reproduce every result. Needs A10.
