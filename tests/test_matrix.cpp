#include "../matrix.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

int failures = 0;

void check(bool passed, const std::string& name) {
    std::cout << (passed ? "pass  " : "FAIL  ") << name << "\n";
    failures += passed ? 0 : 1;
}

template <typename Error, typename Action>
void checkThrows(Action action, const std::string& name) {
    bool threw = false;
    try {
        action();
    } catch (const Error&) {
        threw = true;
    }
    check(threw, name);
}

bool close(double left, double right) { return std::abs(left - right) < 1e-9; }

void testArithmetic() {
    const Matrix a{{1, 2}, {3, 4}};
    const Matrix b{{2, 0}, {1, 3}};
    check(nearlyEqual(a + b, {{3, 2}, {4, 7}}), "adds");
    check(nearlyEqual(a - b, {{-1, 2}, {2, 1}}), "subtracts");
    check(nearlyEqual(a * b, {{4, 6}, {10, 12}}), "multiplies");
    check(!nearlyEqual(a * b, b * a), "multiplying in the other order gives a different answer");
    check(nearlyEqual(a * 0.5, {{0.5, 1}, {1.5, 2}}) && nearlyEqual(0.5 * a, a * 0.5), "multiplies by a number");
    check(nearlyEqual(Matrix{{1, 2, 3}} * Matrix{{4}, {5}, {6}}, {{32}}), "multiplies different shapes");
    check(nearlyEqual(Matrix{{100000}} * Matrix{{100000}}, {{1e10}}), "large products don't overflow");
}

void testCopies() {
    const Matrix original{{1, 2}, {3, 4}};
    Matrix copy = original;
    copy(0, 0) = 99;
    check(original(0, 0) == 1, "changing a copy leaves the original alone");
    Matrix assigned(1, 1);
    assigned = original;
    check(nearlyEqual(assigned, original), "assigns a matrix of another size");
    Matrix self = original;
    self += self;
    check(nearlyEqual(self, original * 2), "adds a matrix to itself");
}

void testTransposeAndDeterminant() {
    const Matrix wide{{1, 2, 3}, {4, 5, 6}};
    check(nearlyEqual(wide.transpose(), {{1, 4}, {2, 5}, {3, 6}}), "transposes");
    check(close(Matrix({{1, 2}, {3, 4}}).determinant(), -2), "2x2 determinant");
    check(close(Matrix({{2, 0, 1}, {1, 3, 2}, {1, 1, 4}}).determinant(), 18), "3x3 determinant");
    check(close(Matrix({{0, 1}, {1, 0}}).determinant(), -1), "determinant when a row swap is needed");
    check(Matrix({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}).determinant() == 0, "singular matrix has determinant 0");
    check(std::abs(Matrix({{1e-8, 0}, {0, 1e-8}}).determinant() - 1e-16) < 1e-28, "small values aren't mistaken for 0");
}

void testInverse() {
    check(nearlyEqual(Matrix({{4, 7}, {2, 6}}).inverse(), {{0.6, -0.7}, {-0.2, 0.4}}), "inverts");
    check(nearlyEqual(Matrix({{0, 1}, {1, 0}}).inverse(), {{0, 1}, {1, 0}}), "inverts when a row swap is needed");
    checkThrows<std::domain_error>([] { Matrix({{1, 2}, {2, 4}}).inverse(); }, "singular matrix has no inverse");

    // Properties that hold for any matrices, checked on random ones. The large
    // diagonal guarantees that each one has an inverse.
    std::mt19937 random(42);
    std::uniform_real_distribution<double> value(-10, 10);
    bool inverses = true;
    bool determinants = true;
    for (std::size_t size = 1; size <= 10; ++size) {
        Matrix a(size, size);
        Matrix b(size, size);
        for (std::size_t row = 0; row < size; ++row) {
            for (std::size_t column = 0; column < size; ++column) {
                a(row, column) = value(random) + (row == column ? 110 : 0);
                b(row, column) = value(random) + (row == column ? 110 : 0);
            }
        }
        inverses = inverses && nearlyEqual(a * a.inverse(), Matrix::identity(size));
        const double expected = a.determinant() * b.determinant();
        determinants = determinants && std::abs((a * b).determinant() / expected - 1) < 1e-9;
    }
    check(inverses, "a matrix times its inverse is the identity, up to 10x10");
    check(determinants, "det(AB) equals det(A) det(B), up to 10x10");
}

void testErrors() {
    const Matrix small{{1, 2}, {3, 4}};
    const Matrix wide{{1, 2, 3}, {4, 5, 6}};
    checkThrows<std::invalid_argument>([&] { small + wide; }, "can't add different sizes");
    checkThrows<std::invalid_argument>([&] { small - wide; }, "can't subtract different sizes");
    checkThrows<std::invalid_argument>([&] { wide * small; }, "can't multiply sizes that don't fit");
    checkThrows<std::invalid_argument>([&] { wide.determinant(); }, "no determinant unless square");
    checkThrows<std::invalid_argument>([&] { wide.inverse(); }, "no inverse unless square");
    checkThrows<std::invalid_argument>([] { Matrix(0, 3); }, "can't have 0 rows");
    checkThrows<std::invalid_argument>([] { Matrix({{1, 2}, {3}}); }, "can't have uneven rows");
    checkThrows<std::out_of_range>([&] { small(2, 0); }, "can't read outside the matrix");
    const double nan = std::numeric_limits<double>::quiet_NaN();
    check(!nearlyEqual(Matrix{{nan}}, Matrix{{nan}}), "NaN never counts as equal");
}

void testPrinting() {
    std::ostringstream out;
    out << Matrix{{1, -2.5}, {10, -0.0}};
    check(out.str() == "[  1  -2.5 ]\n[ 10     0 ]\n", "prints with columns lined up");
}

}  // namespace

int main() {
    testArithmetic();
    testCopies();
    testTransposeAndDeterminant();
    testInverse();
    testErrors();
    testPrinting();
    std::cout << (failures == 0 ? "\nAll tests passed\n" : "\nSome tests failed\n");
    return failures == 0 ? 0 : 1;
}
