# C++ Matrix Calculator

A small C++17 Matrix class that supports addition, subtraction, multiplication, scalar multiplication, transpose and determinant, with a demo program and built-in tests.

## Features
- Header-only Matrix class (matrix.h) with operator overloading for +, -, * and ==
- Transpose, identity matrix and determinant by cofactor expansion
- Input validation: mismatched shapes and non-square determinants throw std::invalid_argument
- Stream output with operator<<
- Self-contained test runner in main.cpp (no test framework needed)

## How to run
Needs a C++17 compiler (g++ or clang++).

~~~
g++ -std=c++17 -Wall -Wextra -o matrix main.cpp
./matrix           # demo, then the tests
./matrix --test    # tests only
~~~

Expected last line: All matrix tests passed.

## Notes
The determinant uses cofactor expansion, which is simple to read but slow for large matrices. Values are doubles compared with ==, so results of long calculations may need a tolerance. This is a learning project, not a replacement for a library such as Eigen.
