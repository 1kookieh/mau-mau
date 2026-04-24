// Minimal, dependency-free test harness.
#include "test_utils.hpp"

#include <iostream>

TestRegistry& TestRegistry::instance() {
    static TestRegistry r;
    return r;
}

int main() {
    int failures = 0;
    for (auto& t : TestRegistry::instance().tests) {
        try {
            t.fn();
            std::cout << "[ OK ] " << t.name << "\n";
        } catch (const std::exception& e) {
            std::cout << "[FAIL] " << t.name << ": " << e.what() << "\n";
            ++failures;
        }
    }
    std::cout << "\n" << (TestRegistry::instance().tests.size() - failures)
              << "/" << TestRegistry::instance().tests.size() << " passed\n";
    return failures == 0 ? 0 : 1;
}
