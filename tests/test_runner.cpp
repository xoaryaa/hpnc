#include "test.hpp"

TEST(runner_checks_pass) {
    CHECK(1 + 1 == 2);
    CHECK_NEAR(0.1 + 0.2, 0.3, 1e-15);
}
