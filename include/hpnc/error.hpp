#pragma once
#include <stdexcept>
#include <string>

namespace hpnc {
// Thrown by a declared function whose body has not been written yet;
// the test runner reports tests that hit it as TODO rather than FAIL.
struct not_implemented : std::logic_error {
    explicit not_implemented(const std::string& fn) : std::logic_error(fn + ": not implemented") {}
};
}  // namespace hpnc
