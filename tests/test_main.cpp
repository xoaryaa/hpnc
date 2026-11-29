#include "test.hpp"
#include "hpnc/error.hpp"
#include <cstdio>
#include <cstring>
#include <exception>
#include <string>

namespace test {
static int g_failures = 0;
static std::string g_log;  // failure details for the current test

std::vector<Case>& registry() { static std::vector<Case> r; return r; }

void fail(const char* file, int line, const char* msg) {
    ++g_failures;
    g_log += "      " + std::string(file) + ":" + std::to_string(line) + ": " + msg + "\n";
}

void fail_near(const char* file, int line, const char* expr, double a, double b, double tol) {
    char buf[256];
    std::snprintf(buf, sizeof buf, "%s: %.17g vs %.17g (|diff| %.3g > tol %.3g)",
                  expr, a, b, std::fabs(a - b), tol);
    fail(file, line, buf);
}
}  // namespace test

// Usage: run_tests [substring]  -- runs only tests whose name contains it.
int main(int argc, char** argv) {
    int pass = 0, failed = 0, todo = 0;
    for (const auto& c : test::registry()) {
        if (argc > 1 && !std::strstr(c.name, argv[1])) continue;
        const int before = test::g_failures;
        bool not_impl = false;
        try {
            c.fn();
        } catch (const hpnc::not_implemented&) {
            not_impl = true;
        } catch (const std::exception& e) {
            ++test::g_failures;
            test::g_log += std::string("      uncaught exception: ") + e.what() + "\n";
        }
        const bool ok = test::g_failures == before;
        const char* status = !ok ? "FAIL" : not_impl ? "TODO" : "PASS";
        std::printf("%s  %s\n%s", status, c.name, test::g_log.c_str());
        test::g_log.clear();
        ++(!ok ? failed : not_impl ? todo : pass);
    }
    std::printf("\n%d passed, %d failed, %d todo\n", pass, failed, todo);
    return failed ? 1 : 0;
}
