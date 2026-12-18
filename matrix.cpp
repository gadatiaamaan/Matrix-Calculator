#include "matrix.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

std::string sizeOf(const Matrix& matrix) {
    return std::to_string(matrix.rows()) + "x" + std::to_string(matrix.columns());
}

// The row at or below `column` with the largest value in that column. Dividing
// by the largest value keeps rounding errors small (partial pivoting).
std::size_t findPivot(const Matrix& matrix, std::size_t column) {
    std::size_t pivot = column;
    for (std::size_t row = column + 1; row < matrix.rows(); ++row) {
        if (std::abs(matrix(row, column)) > std::abs(matrix(pivot, column))) {
            pivot = row;
        }
    }
    return pivot;
}

// Rounding can leave a tiny number where the exact answer is zero. Anything
// below this limit, which scales with the matrix, is treated as zero.
double zeroLimit(const Matrix& matrix) {
    double largest = 0.0;
    for (std::size_t row = 0; row < matrix.rows(); ++row) {
        for (std::size_t column = 0; column < matrix.columns(); ++column) {
            largest = std::max(largest, std::abs(matrix(row, column)));
        }
    }
    return largest * static_cast<double>(matrix.rows()) * std::numeric_limits<double>::epsilon();
}

}  // namespace

Matrix::Matrix(std::size_t rows, std::size_t columns) : rows_(rows), columns_(columns) {
    if (rows == 0 || columns == 0) {
        throw std::invalid_argument("A matrix needs at least 1 row and 1 column");
    }
    values_.assign(rows * columns, 0.0);
}

Matrix::Matrix(std::initializer_list<std::initializer_list<double>> rows)
    : Matrix(rows.size(), rows.size() == 0 ? 0 : rows.begin()->size()) {
    auto next = values_.begin();
    for (const auto& row : rows) {
        if (row.size() != columns_) {
            throw std::invalid_argument("Every row needs the same number of values");
        }
        next = std::copy(row.begin(), row.end(), next);
    }
}

Matrix Matrix::identity(std::size_t size) {
    Matrix result(size, size);
    for (std::size_t i = 0; i < size; ++i) {
        result(i, i) = 1.0;
    }
    return result;
}

std::size_t Matrix::index(std::size_t row, std::size_t column) const {
    if (row >= rows_ || column >= columns_) {
        throw std::out_of_range("That position is outside the matrix");
    }
    return row * columns_ + column;
}

double& Matrix::operator()(std::size_t row, std::size_t column) {
    return values_[index(row, column)];
}

double Matrix::operator()(std::size_t row, std::size_t column) const {
    return values_[index(row, column)];
}

void Matrix::requireSameSize(const Matrix& other) const {
    if (rows_ != other.rows_ || columns_ != other.columns_) {
        throw std::invalid_argument("The matrices must be the same size, but these are " +
                                    sizeOf(*this) + " and " + sizeOf(other));
    }
}

void Matrix::swapRows(std::size_t first, std::size_t second) {
    for (std::size_t column = 0; column < columns_; ++column) {
        std::swap((*this)(first, column), (*this)(second, column));
    }
}

Matrix& Matrix::operator+=(const Matrix& other) {
    requireSameSize(other);
    for (std::size_t i = 0; i < values_.size(); ++i) {
        values_[i] += other.values_[i];
    }
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    requireSameSize(other);
    for (std::size_t i = 0; i < values_.size(); ++i) {
        values_[i] -= other.values_[i];
    }
    return *this;
}

Matrix& Matrix::operator*=(double scalar) {
    for (double& value : values_) {
        value *= scalar;
    }
    return *this;
}

Matrix Matrix::transpose() const {
    Matrix result(columns_, rows_);
    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t column = 0; column < columns_; ++column) {
            result(column, row) = (*this)(row, column);
        }
    }
    return result;
}

// Gaussian elimination: clear the values below the diagonal, then multiply
// along the diagonal. This takes O(n^3) steps, where expanding by cofactors
// would take O(n!).
double Matrix::determinant() const {
    if (!isSquare()) {
        throw std::invalid_argument("Only a square matrix has a determinant, but this is " + sizeOf(*this));
    }

    Matrix work = *this;
    const double limit = zeroLimit(work);
    double result = 1.0;

    for (std::size_t column = 0; column < columns_; ++column) {
        const std::size_t pivot = findPivot(work, column);
        if (std::abs(work(pivot, column)) <= limit) {
            return 0.0;
        }
        if (pivot != column) {
            work.swapRows(pivot, column);
            result = -result;  // Each swap flips the sign
        }
        result *= work(column, column);

        for (std::size_t row = column + 1; row < rows_; ++row) {
            const double factor = work(row, column) / work(column, column);
            for (std::size_t i = column; i < columns_; ++i) {
                work(row, i) -= factor * work(column, i);
            }
        }
    }
    return result;
}

// Gauss-Jordan elimination: the steps that turn this matrix into the identity
// also turn the identity into the inverse.
Matrix Matrix::inverse() const {
    if (!isSquare()) {
        throw std::invalid_argument("Only a square matrix has an inverse, but this is " + sizeOf(*this));
    }

    Matrix work = *this;
    Matrix result = identity(rows_);
    const double limit = zeroLimit(work);

    for (std::size_t column = 0; column < columns_; ++column) {
        const std::size_t pivot = findPivot(work, column);
        if (std::abs(work(pivot, column)) <= limit) {
            throw std::domain_error("This matrix has no inverse because its determinant is 0");
        }
        work.swapRows(pivot, column);
        result.swapRows(pivot, column);

        const double divisor = work(column, column);
        for (std::size_t i = 0; i < columns_; ++i) {
            work(column, i) /= divisor;
            result(column, i) /= divisor;
        }

        for (std::size_t row = 0; row < rows_; ++row) {
            if (row == column) {
                continue;
            }
            const double factor = work(row, column);
            for (std::size_t i = 0; i < columns_; ++i) {
                work(row, i) -= factor * work(column, i);
                result(row, i) -= factor * result(column, i);
            }
        }
    }
    return result;
}

Matrix operator+(Matrix left, const Matrix& right) {
    left += right;
    return left;
}

Matrix operator-(Matrix left, const Matrix& right) {
    left -= right;
    return left;
}

Matrix operator*(const Matrix& left, const Matrix& right) {
    if (left.columns() != right.rows()) {
        throw std::invalid_argument("The first matrix needs as many columns as the second has rows, but these are " +
                                    sizeOf(left) + " and " + sizeOf(right));
    }
    Matrix result(left.rows(), right.columns());
    for (std::size_t row = 0; row < left.rows(); ++row) {
        for (std::size_t i = 0; i < left.columns(); ++i) {
            for (std::size_t column = 0; column < right.columns(); ++column) {
                result(row, column) += left(row, i) * right(i, column);
            }
        }
    }
    return result;
}

Matrix operator*(Matrix matrix, double scalar) {
    matrix *= scalar;
    return matrix;
}

Matrix operator*(double scalar, Matrix matrix) {
    matrix *= scalar;
    return matrix;
}

bool nearlyEqual(const Matrix& left, const Matrix& right, double tolerance) {
    if (left.rows() != right.rows() || left.columns() != right.columns()) {
        return false;
    }
    for (std::size_t row = 0; row < left.rows(); ++row) {
        for (std::size_t column = 0; column < left.columns(); ++column) {
            // Written this way round so that NaN counts as different
            if (!(std::abs(left(row, column) - right(row, column)) <= tolerance)) {
                return false;
            }
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& out, const Matrix& matrix) {
    // Format every value first, so each column can be as wide as its widest value
    std::vector<std::string> cells;
    std::vector<std::size_t> widths(matrix.columns(), 0);
    for (std::size_t row = 0; row < matrix.rows(); ++row) {
        for (std::size_t column = 0; column < matrix.columns(); ++column) {
            std::ostringstream cell;
            const double value = matrix(row, column);
            cell << std::setprecision(10) << (value == 0.0 ? 0.0 : value);  // Avoids printing -0
            cells.push_back(cell.str());
            widths[column] = std::max(widths[column], cells.back().size());
        }
    }

    for (std::size_t row = 0; row < matrix.rows(); ++row) {
        out << "[";
        for (std::size_t column = 0; column < matrix.columns(); ++column) {
            const std::string& cell = cells[row * matrix.columns() + column];
            out << (column == 0 ? " " : "  ") << std::string(widths[column] - cell.size(), ' ') << cell;
        }
        out << " ]\n";
    }
    return out;
}
