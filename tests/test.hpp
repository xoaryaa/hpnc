#pragma once
#include <cmath>
#include <vector>

namespace test {
struct Case { const char* name; void (*fn)(); };
std::vector<Case>& registry();
struct Register { Register(const char* n, void (*f)()) { registry().push_back({n, f}); } };
void fail(const char* file, int line, const char* msg);
void fail_near(const char* file, int line, const char* expr, double a, double b, double tol);
}  // namespace test

#define TEST(name)                                             \
    static void test_##name();                                 \
    static test::Register test_reg_##name(#name, test_##name); \
    static void test_##name()

#define CHECK(cond) \
    do { if (!(cond)) test::fail(__FILE__, __LINE__, "CHECK(" #cond ")"); } while (0)

#define CHECK_NEAR(a, b, tol)                                             \
    do { const double a_ = (a), b_ = (b), t_ = (tol);                     \
         if (!(std::fabs(a_ - b_) <= t_))                                 \
             test::fail_near(__FILE__, __LINE__, #a " vs " #b, a_, b_, t_); \
    } while (0)
