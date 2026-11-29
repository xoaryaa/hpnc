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

## Layout

- `include/hpnc/` – public headers
- `src/` – library sources and the `hpnc` driver (`src/main.cpp`)
- `tests/` – unit tests (`TEST`, `CHECK`, `CHECK_NEAR` from `tests/test.hpp`)
