# Roadmap

I'm building a sparse conjugate gradient (CG) solver for the 2D Poisson equation in C++17 with OpenMP,
and then using it to study silent data corruption: what happens to CG when a bit flip corrupts the
sparse matrix-vector product or one of its vectors, and how cheaply those errors can be detected.
The second part grows out of my research on fault-tolerant neural networks in Prof. Brandon Reagen's group,
where memory faults corrupt model weights; here the same question is asked of an iterative solver.

## Phase 1: serial foundations

- [x] Project skeleton: README, Makefile (`make`, `make test`, `make clean`, OpenMP on/off), source layout
- [x] Small unit-test runner, so every kernel is checked as it is written
- [x] Compressed sparse row (CSR) matrix type with validation
- [ ] Assemble the 5-point Laplacian on an n×n interior grid with Dirichlet boundary (`poisson2d`)
- [x] Matrix Market export and a scipy cross-check for debugging
- [ ] Serial CSR sparse matrix-vector product (SpMV), tested against a dense reference
- [ ] Vector kernels: `dot`, `axpy`, `nrm2`
- [ ] Unpreconditioned CG: relative-residual stopping test, iteration count and residual history,
      verified on a manufactured solution
- [ ] Benchmark driver (problem size, tolerance, threads) writing CSV results
- [ ] Convergence plots: residual vs iteration for several grid sizes

## Phase 2: performance

- [ ] Thread-scaling harness (strong scaling of SpMV and of a full CG solve)
- [ ] OpenMP SpMV and vector kernels, with reductions, matching the serial results to rounding
- [x] Memory-bandwidth microbenchmark (STREAM-style copy and triad)
- [ ] Performance model: bytes and flops per SpMV and per CG iteration, arithmetic intensity,
      and the roofline prediction for my machine (`docs/performance.md`)
- [ ] Roofline plot with measured points
- [ ] Jacobi-preconditioned CG, compared with plain CG

## Phase 3: resilience to silent data corruption

- [x] Bit-flip utility for doubles and an injection configuration (location, iteration, bit, seed)
- [ ] Injection hooks inside CG: flip one bit in one entry of q = Ap, or of p, r or x, at a chosen iteration
- [ ] Experiment sweep over bit position, iteration, location and seed, classifying each run as
      converged correctly, converged late, silently wrong (recursive residual below tolerance but true
      residual ‖b − Ax‖/‖b‖ at least 10× the tolerance), or not converged
- [ ] Plots of outcome vs bit position (sign, exponent, mantissa) and vs iteration
- [ ] Detector: every k iterations, compare the true residual b − Ax with the recursive residual,
      and roll back to a checkpoint on mismatch
- [ ] Detection rate and overhead for several values of k
- [ ] Write-up of the findings (`docs/findings.md`)
- [ ] Final README with figures and steps to reproduce every result

---

The numerical code (matrix assembly, SpMV, the vector kernels, CG and PCG, the OpenMP versions,
fault injection and the detector) and the analysis are my own work. For the rest, including the build setup, test harness,
benchmark drivers and plotting scripts, I relied on Claude.
