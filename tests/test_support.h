#ifndef STAGE2_TEST_SUPPORT_H
#define STAGE2_TEST_SUPPORT_H

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <string>

namespace stage2 {

inline bool nearly_equal(double actual, double expected) {
    if (!std::isfinite(actual) || !std::isfinite(expected)) return false;
    const double scale = std::max(1.0, std::max(std::fabs(actual), std::fabs(expected)));
    return std::fabs(actual - expected) <= 1e-9 * scale;
}

class Tests {
public:
    void expect(bool condition, const std::string& message) {
        if (!condition) {
            ++failed_checks_;
            std::cerr << "    " << message << '\n';
        }
    }

    void number(double actual, double expected, const std::string& message) {
        if (!nearly_equal(actual, expected)) {
            ++failed_checks_;
            std::cerr << "    " << message << ": expected " << expected
                      << ", got " << actual << '\n';
        }
    }

    template <typename Vector>
    void vector(const Vector& actual, double x, double y, double z) {
        number(actual.x(), x, "x");
        number(actual.y(), y, "y");
        number(actual.z(), z, "z");
    }

    template <typename Function>
    void run(const std::string& name, Function test) {
        ++cases_;
        const int before = failed_checks_;
        try {
            test();
        } catch (const std::exception& error) {
            expect(false, std::string("exception: ") + error.what());
        } catch (...) {
            expect(false, "unknown exception");
        }
        if (failed_checks_ == before) {
            std::cout << "[PASS] " << name << '\n';
        } else {
            ++failed_cases_;
            std::cout << "[FAIL] " << name << '\n';
        }
    }

    int finish() const {
        std::cout << "\n" << (cases_ - failed_cases_) << '/' << cases_
                  << " cases passed; " << failed_checks_ << " failed checks.\n";
        return failed_cases_ == 0 ? 0 : 1;
    }

private:
    int cases_ = 0;
    int failed_cases_ = 0;
    int failed_checks_ = 0;
};

} // namespace stage2
#endif
