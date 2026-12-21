// Demo and tests for the Matrix class.
// Build and run:  g++ -std=c++17 -Wall -Wextra -o matrix main.cpp && ./matrix
// Run only the tests:  ./matrix --test
#include <cstring>
#include <iostream>

#include "matrix.h"

static int failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << "FAILED: " #cond " (line " << __LINE__ << ")\n";    \
            ++failures;                                                      \
        }                                                                    \
    } while (0)

template <typename F>
static bool throwsInvalidArgument(F f) {
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static int runTests() {
    Matrix a{{1, 2}, {3, 4}};
    Matrix b{{5, 6}, {7, 8}};

    CHECK((a + b) == (Matrix{{6, 8}, {10, 12}}));
    CHECK((b - a) == (Matrix{{4, 4}, {4, 4}}));
    CHECK((a * b) == (Matrix{{19, 22}, {43, 50}}));
    CHECK((a * 2.0) == (Matrix{{2, 4}, {6, 8}}));
    CHECK((a * Matrix::identity(2)) == a);
    CHECK(a.transpose() == (Matrix{{1, 3}, {2, 4}}));

    Matrix wide{{1, 2, 3}, {4, 5, 6}};
    CHECK(wide.transpose().rows() == 3 && wide.transpose().cols() == 2);
    CHECK((wide * wide.transpose()) == (Matrix{{14, 32}, {32, 77}}));

    CHECK(a.determinant() == -2.0);
    CHECK((Matrix{{2, 1, 0}, {1, 3, 1}, {0, 1, 2}}).determinant() == 8.0);
    CHECK(Matrix::identity(4).determinant() == 1.0);

    CHECK(throwsInvalidArgument([&] { return a + wide; }));
    CHECK(throwsInvalidArgument([&] { return a * wide.transpose() * wide.transpose(); }));
    CHECK(throwsInvalidArgument([&] { return wide.determinant(); }));
    CHECK(throwsInvalidArgument([] { return Matrix(0, 3); }));

    if (failures == 0) std::cout << "All matrix tests passed.\n";
    return failures == 0 ? 0 : 1;
}

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "--test") == 0) return runTests();

    Matrix a{{1, 2}, {3, 4}};
    Matrix b{{5, 6}, {7, 8}};
    std::cout << "A =\n" << a << "B =\n" << b;
    std::cout << "A + B =\n" << (a + b);
    std::cout << "A * B =\n" << (a * b);
    std::cout << "transpose(A) =\n" << a.transpose();
    std::cout << "det(A) = " << a.determinant() << "\n";
    return runTests();
}
