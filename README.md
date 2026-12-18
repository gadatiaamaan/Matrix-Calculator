# Matrix Calculator

[![CI](https://github.com/gadatiaamaan/Matrix-Calculator/actions/workflows/ci.yml/badge.svg)](https://github.com/gadatiaamaan/Matrix-Calculator/actions/workflows/ci.yml)

A command-line matrix calculator and a small, tested `Matrix` class in C++17, with no dependencies.

It adds, subtracts, multiplies, scales, and transposes matrices, and finds determinants and inverses.

```
Choice: 7

Square matrix
  Rows and columns: 2
  Row 1: 4 7
  Row 2: 2 6

Result:
[  0.6  -0.7 ]
[ -0.2   0.4 ]
```

**The short version:** the [Overview](docs/OVERVIEW.md) covers what it does and how it's built, in two minutes.

## Run it

You need `make` and a C++17 compiler.

```sh
make run        # build and start the calculator
make test       # run the tests
make sanitize   # run the tests with memory and undefined behavior checks
make leakcheck  # run the tests under Valgrind (Linux)
```

## Use the class

```cpp
#include "matrix.h"

const Matrix a{{4, 7}, {2, 6}};
const Matrix b = a.inverse();

std::cout << a * b;            // the identity matrix
std::cout << a.determinant();  // 10
```

## Design

- **Memory:** values sit in one `std::vector`, stored row by row. The vector handles copying and cleanup, so the class needs no destructor or copy functions. The first version used `int**` and crashed when a matrix was copied, because both copies freed the same memory.
- **Determinant and inverse:** both use Gaussian elimination with partial pivoting, which takes O(n³) steps. Expanding by cofactors would take O(n!).
- **Rounding:** values are `double`, so a result that should be zero can come out as a tiny number. Pivots below a limit that scales with the matrix count as zero. A nearly singular matrix can therefore be reported as having no inverse.
- **Errors:** operations that aren't defined for the given sizes throw an exception with both sizes in the message. The calculator asks again after invalid input.

## Files

| File | Contents |
| --- | --- |
| `matrix.h`, `matrix.cpp` | The `Matrix` class |
| `main.cpp` | The menu and input handling |
| `tests/test_matrix.cpp` | Tests, including properties checked on random matrices up to 10x10 |
| `algorithm.txt` | How each operation works, step by step |

![Class diagram: the calculator's functions use the Matrix class](Matrixulator%20UML.png)

I first wrote this for a C++ class in 2022 and have since rebuilt it.
