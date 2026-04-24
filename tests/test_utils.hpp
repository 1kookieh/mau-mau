#pragma once

#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct TestCase {
    std::string name;
    std::function<void()> fn;
};

struct TestRegistry {
    std::vector<TestCase> tests;
    static TestRegistry& instance();
};

struct TestRegistrar {
    TestRegistrar(const std::string& name, std::function<void()> fn) {
        TestRegistry::instance().tests.push_back({name, std::move(fn)});
    }
};

#define TEST(name)                                                            \
    static void name();                                                       \
    static TestRegistrar reg_##name(#name, name);                             \
    static void name()

#define ASSERT_TRUE(cond)                                                     \
    do { if (!(cond)) throw std::runtime_error("ASSERT_TRUE failed: " #cond); } while (0)

#define ASSERT_EQ(a, b)                                                       \
    do {                                                                      \
        auto _a = (a); auto _b = (b);                                         \
        if (!(_a == _b)) {                                                    \
            std::ostringstream _oss;                                          \
            _oss << "ASSERT_EQ failed: " #a " != " #b " ("                    \
                 << _a << " vs " << _b << ")";                                \
            throw std::runtime_error(_oss.str());                             \
        }                                                                     \
    } while (0)
