# Matrix Calculator at a Glance

**A command-line calculator for matrix math, built on a small, tested C++17 class with no dependencies.**

---

## In plain terms

A matrix is a grid of numbers. Matrices are used in 3D graphics, engineering, statistics, and machine learning, but working with them by hand is slow and easy to get wrong.

Matrix Calculator does the work:

- **Seven operations:** add, subtract, multiply, multiply by a number, transpose, determinant, and inverse.
- **Less typing:** enter a whole row at once. The calculator works out what size the second matrix has to be, so you can't enter one that doesn't fit.
- **Forgiving:** a typo gets a short explanation and another try, not a crash.

It began as a C++ class project in 2022 and has since been rebuilt.

## For engineers

A reusable **`Matrix` class** in **C++17**, with a separate command-line program on top of it.

- **Automatic memory management:** values sit in one `std::vector`, stored row by row. The class needs no destructor or copy functions.
- **Numerically careful:** determinants and inverses use Gaussian elimination with partial pivoting, in O(n³) steps.
- **Clear errors:** an operation that isn't defined for the given matrices throws an exception that explains why.
- **Tested:** 31 checks, including mathematical rules verified on random matrices up to 10x10.
- **Strict builds:** compiles without warnings under `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`. The CI workflow is set up to build with both GCC and Clang.

---

## A two-minute tour

Start it with `make run`, then try these:

| Choice | Enter | What it shows |
|---|---|---|
| **3, Multiply** | 2 rows, 2 columns, `1 2`, `3 4`, then 2 columns, `2 0`, `1 3` | The result, `4 6` and `10 12`. It never asks for the second matrix's rows, because they have to match |
| **7, Inverse** | Size 2, `4 7`, `2 6` | Decimal results with the columns lined up |
| **7, Inverse** | Size 2, `1 2`, `2 4` | A matrix with no inverse, and the reason |
| **6, Determinant** | Size 2, `1 2`, `3 4` | The determinant, -2 |
| **Any** | `abc` or `-2` as a size | The calculator asks again |

---

## Questions and answers

**Why rebuild it?**
The first version did basic math correctly but broke easily. Copying a matrix crashed it, letters typed as a size made it print the same message forever, and 100000 × 100000 gave the wrong answer. The rebuild fixed each of these and added four operations.

**What were the hardest problems?**
- **Memory ownership.** The first version managed memory by hand with `int**`. Copying a matrix copied only the pointer, so both copies freed the same memory. Storing the values in a `std::vector` removes that whole kind of bug.
- **Rounding.** Computers store decimals approximately, so a value that should be exactly zero can come out as a tiny number. The code treats values below a small limit as zero, and the limit scales with the matrix so that small but real values still count.

**Why Gaussian elimination?**
The method often taught first, expanding by cofactors, takes about n! steps. For a 10x10 matrix that is millions of steps, where elimination takes about a thousand.

**How is it tested?**
Results are compared with known answers, and invalid operations must be rejected. Two rules are also checked on random matrices: a matrix times its inverse is the identity, and det(AB) = det(A) × det(B).

**What are its limits?**
The calculator accepts up to 10 rows and columns, though the class itself has no fixed limit. A nearly singular matrix can be reported as having no inverse.

---

## Key facts

| | |
|---|---|
| **Stack** | C++17 and Make, with no other dependencies |
| **Tests** | 31 checks: `make test` |
| **Operations** | Add, subtract, multiply, multiply by a number, transpose, determinant, inverse |
| **Setup** | One command: `make run` |

## Links

- **Source code:** [github.com/gadatiaamaan/Matrix-Calculator](https://github.com/gadatiaamaan/Matrix-Calculator)
- **How each operation works:** [algorithm.txt](../algorithm.txt)
- **Class diagram:** [Matrixulator UML.png](../Matrixulator%20UML.png)
- **Run it and use the class:** [README.md](../README.md)
