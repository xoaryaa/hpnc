#pragma once
#include <cstddef>

namespace hpnc {
// STREAM-style memory-bandwidth measurement on three arrays of n doubles,
// initialised a = 1, b = 2, c = 0 (in parallel, so pages are first touched by
// the threads that use them). Each of `reps` repetitions runs
//   copy:  c = a            (16n bytes: one read, one write)
//   triad: a = b + 3 c      (24n bytes: two reads, one write)
// Write-allocate traffic is not counted, as in STREAM. Bandwidths are in
// GB/s (1e9 bytes/s) from the fastest repetition; checksum is the sum of a
// afterwards, n * a_reps with a_0 = 1 and a_k = 2 + 3 a_{k-1}.
// Throws std::invalid_argument if n == 0 or reps < 1.
struct StreamResult {
    double copy_gbs;
    double triad_gbs;
    double checksum;
};
StreamResult stream_bench(std::size_t n, int reps);
}  // namespace hpnc
