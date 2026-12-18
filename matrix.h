#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>
#include <initializer_list>
#include <iosfwd>
#include <vector>

// A matrix of real numbers.
//
// Operations that aren't defined for the given sizes, such as adding a 2x2 to
// a 3x3, throw std::invalid_argument. Reading outside the matrix throws
// std::out_of_range.
class Matrix {
public:
    // A rows x columns matrix filled with zeros. Both must be at least 1.
    Matrix(std::size_t rows, std::size_t columns);

    // Lets a matrix be written as Matrix m{{1, 2}, {3, 4}};
    Matrix(std::initializer_list<std::initializer_list<double>> rows);

    static Matrix identity(std::size_t size);

    std::size_t rows() const { return rows_; }
    std::size_t columns() const { return columns_; }
    bool isSquare() const { return rows_ == columns_; }

    // Element access, counting from 0
    double& operator()(std::size_t row, std::size_t column);
    double operator()(std::size_t row, std::size_t column) const;

    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(double scalar);

    Matrix transpose() const;

    // Both need a square matrix. inverse() also throws std::domain_error when
    // the matrix is singular, which means it has no inverse.
    double determinant() const;
    Matrix inverse() const;

private:
    std::size_t index(std::size_t row, std::size_t column) const;
    void requireSameSize(const Matrix& other) const;
    void swapRows(std::size_t first, std::size_t second);

    std::size_t rows_;
    std::size_t columns_;
    // One block of memory, stored row by row. std::vector frees it and copies
    // it correctly, so the class needs no destructor or copy functions.
    std::vector<double> values_;
};

Matrix operator+(Matrix left, const Matrix& right);
Matrix operator-(Matrix left, const Matrix& right);
Matrix operator*(const Matrix& left, const Matrix& right);
Matrix operator*(Matrix matrix, double scalar);
Matrix operator*(double scalar, Matrix matrix);

// True when the sizes match and every pair of values is within the tolerance
bool nearlyEqual(const Matrix& left, const Matrix& right, double tolerance = 1e-9);

// Prints one row per line with the columns lined up
std::ostream& operator<<(std::ostream& out, const Matrix& matrix);

#endif
