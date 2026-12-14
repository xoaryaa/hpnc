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
make test SANITIZE=1   # same, under AddressSanitizer + UndefinedBehaviorSanitizer
make clean
```

`make test` prints PASS, FAIL or TODO for each test; TODO marks a declared function that is not
implemented yet and does not fail the run. `build/omp/run_tests <substring>` runs a subset.
Extra compiler flags can be passed on the command line, e.g. `make CXXFLAGS="-O3 -Werror"`;
the required flags are always added. Every push to `main` is built and tested with warnings as
errors (GCC with and without OpenMP, Clang serial, GCC serial with sanitizers) by
`.github/workflows/ci.yml`. The sanitizer build lives in its own directory (`build/omp-san`,
`build/serial-san`) and stops at the first out-of-bounds access, use of freed memory, signed
overflow or similar error, so an indexing bug in a CSR kernel fails the tests instead of
silently returning a wrong number.

## Build and machine info

`hpnc info` (or plain `hpnc`) prints, as key,value CSV, the git commit the binary was built from
(with `-dirty` if there were uncommitted changes), the compiler version, the OpenMP version (or
`off`), the CPU model, the logical CPU count and the default OpenMP thread count. Saved next to
a set of benchmark results, it ties each number to the build and machine that produced it.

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
prints a CSV row with the best bandwidth over REPS repetitions (default 10). The thread count
comes from `OMP_NUM_THREADS`; `--threads` sweeps several counts in one run, one row each:

```sh
build/omp/hpnc stream --threads 1,2,4,8
```

The triad bandwidth is the memory roof for the roofline model of SpMV.

`scripts/plot_scaling.py` plots any CSV columns against its `threads` column (needs Python 3 with
matplotlib); `--ideal` adds perfect-scaling reference lines, and several files (say, two machines)
share one figure:

```sh
build/omp/hpnc stream --threads 1,2,4,8 > stream.csv
python3 scripts/plot_scaling.py stream.csv -o stream.png --ideal
```

## Layout

- `include/hpnc/` – public headers
- `src/` – library sources and the `hpnc` driver (`src/main.cpp`)
- `scripts/` – Python helpers (scipy cross-check, scaling plots)
- `tests/` – unit tests (`TEST`, `CHECK`, `CHECK_NEAR` from `tests/test.hpp`)
