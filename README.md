# hpnc

I'm building a sparse conjugate gradient (CG) solver for the 2D Poisson equation in C++17 with
OpenMP, and using it to study how silent data corruption (bit flips in the matrix-vector product
or the solver's vectors) affects CG and how cheaply it can be detected. See [ROADMAP.md](ROADMAP.md)
for the plan and progress.

## Build

Requires a C++17 compiler (GCC or Clang) and GNU make.

```sh
make              # OpenMP build  -> build/omp/hpnc
make OPENMP=0     # serial build  -> build/serial/hpnc
make test         # build and run the unit tests (also accepts OPENMP=0)
make clean
```

`make test` prints PASS, FAIL or TODO for each test; TODO marks a declared function that is not
implemented yet and does not fail the run. `build/omp/run_tests <substring>` runs a subset.
Extra compiler flags can be passed on the command line, e.g. `make CXXFLAGS="-O3 -Werror"`;
the required flags are always added. Every push to `main` is built and tested with warnings as
errors (GCC with and without OpenMP, Clang serial) by `.github/workflows/ci.yml`.

## Debugging the matrix

`hpnc poisson-mtx N FILE` writes the Poisson matrix in Matrix Market format, and
`scripts/check_poisson.py FILE N` compares it entry by entry with a scipy reference
(needs Python 3 with scipy):

```sh
build/omp/hpnc poisson-mtx 8 A.mtx && python3 scripts/check_poisson.py A.mtx 8
```

## Memory bandwidth

`hpnc stream [N [REPS]]` runs STREAM-style copy (`c = a`) and triad (`a = b + 3c`) kernels on
three arrays of N doubles (default 2^25, about 268 MB each, well beyond the last-level cache) and
prints one CSV row with the best bandwidth over REPS repetitions (default 10). The thread count
comes from `OMP_NUM_THREADS`, so a scaling sweep is:

```sh
for t in 1 2 4 8; do OMP_NUM_THREADS=$t build/omp/hpnc stream | tail -n 1; done
```

The triad bandwidth is the memory roof for the roofline model of SpMV.

## Layout

- `include/hpnc/` – public headers
- `src/` – library sources and the `hpnc` driver (`src/main.cpp`)
- `scripts/` – Python helpers (scipy cross-check)
- `tests/` – unit tests (`TEST`, `CHECK`, `CHECK_NEAR` from `tests/test.hpp`)
