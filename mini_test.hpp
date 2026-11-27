// Minimal test harness - no external dependencies.
// Provided to the candidate as-is; it is NOT part of the exercise.
#ifndef MINI_TEST_HPP
#define MINI_TEST_HPP

#include <cstdio>
#include <sstream>
#include <string>
#include <vector>

namespace minitest {

struct Case {
    const char* name;
    void (*fn)();
};

inline std::vector<Case>& registry() { static std::vector<Case> r; return r; }
inline bool& currentFailed() { static bool b = false; return b; }

struct Registrar {
    Registrar(const char* n, void (*f)()) { registry().push_back(Case{n, f}); }
};

inline void report(const char* file, int line, const std::string& msg) {
    currentFailed() = true;
    std::printf("    FAIL %s:%d: %s\n", file, line, msg.c_str());
}

template <class T>
std::string str(const T& v) { std::ostringstream o; o << v; return o.str(); }
inline std::string str(unsigned char v) { std::ostringstream o; o << static_cast<int>(v); return o.str(); }
inline std::string str(bool v) { return v ? "true" : "false"; }

inline int runAll() {
    int failed = 0;
    for (std::size_t i = 0; i < registry().size(); ++i) {
        currentFailed() = false;
        std::printf("[ RUN  ] %s\n", registry()[i].name);
        registry()[i].fn();
        if (currentFailed()) { ++failed; std::printf("[ FAIL ] %s\n", registry()[i].name); }
        else                 { std::printf("[  OK  ] %s\n", registry()[i].name); }
    }
    std::printf("\n%d/%d tests passed\n", static_cast<int>(registry().size()) - failed,
                static_cast<int>(registry().size()));
    return failed == 0 ? 0 : 1;
}

} // namespace minitest

#define TEST(name)                                                   \
    static void name();                                              \
    static minitest::Registrar minitest_reg_##name(#name, &name);    \
    static void name()

#define CHECK(cond)                                                  \
    do { if (!(cond)) minitest::report(__FILE__, __LINE__, "CHECK(" #cond ") failed"); } while (0)

// Like CHECK, but aborts the current test (use before indexing into a container).
#define REQUIRE(cond)                                                \
    do { if (!(cond)) { minitest::report(__FILE__, __LINE__, "REQUIRE(" #cond ") failed"); return; } } while (0)

#define CHECK_EQ(a, b)                                               \
    do {                                                             \
        auto minitest_a = (a);                                       \
        auto minitest_b = (b);                                       \
        if (!(minitest_a == minitest_b))                             \
            minitest::report(__FILE__, __LINE__,                     \
                std::string("CHECK_EQ(" #a ", " #b ") -> ") +        \
                minitest::str(minitest_a) + " != " + minitest::str(minitest_b)); \
    } while (0)

#define MINITEST_MAIN int main() { return minitest::runAll(); }

#endif // MINI_TEST_HPP
