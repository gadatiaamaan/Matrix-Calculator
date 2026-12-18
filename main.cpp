#include "matrix.h"

#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr int kMaxSize = 10;

// Thrown when there is no more input, for example after Ctrl+D
struct EndOfInput : std::exception {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw EndOfInput();
    }
    return line;
}

// Reads a line of numbers. Returns false if anything else is on the line.
bool parseNumbers(const std::string& line, std::vector<double>& numbers) {
    numbers.clear();
    std::istringstream words(line);
    std::string word;
    while (words >> word) {
        try {
            std::size_t used = 0;
            const double number = std::stod(word, &used);
            if (used != word.size() || !std::isfinite(number)) {
                return false;
            }
            numbers.push_back(number);
        } catch (const std::logic_error&) {  // Not a number, or too large
            return false;
        }
    }
    return true;
}

std::vector<double> readNumbers(const std::string& prompt, std::size_t count) {
    std::vector<double> numbers;
    while (!parseNumbers(readLine(prompt), numbers) || numbers.size() != count) {
        std::cout << "  Please enter " << count << (count == 1 ? " number." : " numbers separated by spaces.") << "\n";
    }
    return numbers;
}

int readInteger(const std::string& prompt, int low, int high) {
    while (true) {
        const double number = readNumbers(prompt, 1)[0];
        if (number >= low && number <= high && number == std::floor(number)) {
            return static_cast<int>(number);
        }
        std::cout << "  Please enter a whole number from " << low << " to " << high << ".\n";
    }
}

std::size_t readSize(const std::string& prompt) {
    return static_cast<std::size_t>(readInteger(prompt, 1, kMaxSize));
}

Matrix readValues(std::size_t rows, std::size_t columns) {
    Matrix matrix(rows, columns);
    for (std::size_t row = 0; row < rows; ++row) {
        const std::vector<double> values = readNumbers("  Row " + std::to_string(row + 1) + ": ", columns);
        for (std::size_t column = 0; column < columns; ++column) {
            matrix(row, column) = values[column];
        }
    }
    return matrix;
}

Matrix readMatrix(const std::string& name) {
    std::cout << "\n" << name << "\n";
    const std::size_t rows = readSize("  Rows: ");
    const std::size_t columns = readSize("  Columns: ");
    return readValues(rows, columns);
}

Matrix readSquareMatrix() {
    std::cout << "\nSquare matrix\n";
    const std::size_t size = readSize("  Rows and columns: ");
    return readValues(size, size);
}

// The second matrix has to be the same size as the first
Matrix readSameSize(const Matrix& first) {
    std::cout << "\nSecond matrix, also " << first.rows() << "x" << first.columns() << "\n";
    return readValues(first.rows(), first.columns());
}

// The second matrix needs as many rows as the first has columns
Matrix readMultiplier(const Matrix& first) {
    std::cout << "\nSecond matrix, with " << first.columns() << (first.columns() == 1 ? " row" : " rows") << "\n";
    const std::size_t columns = readSize("  Columns: ");
    return readValues(first.columns(), columns);
}

void showMenu() {
    std::cout << "\nWhat would you like to do?\n"
              << "  1  Add\n"
              << "  2  Subtract\n"
              << "  3  Multiply\n"
              << "  4  Multiply by a number\n"
              << "  5  Transpose\n"
              << "  6  Determinant\n"
              << "  7  Inverse\n"
              << "  0  Quit\n";
}

void calculate(int choice) {
    if (choice == 6) {
        const double determinant = readSquareMatrix().determinant();
        std::cout << "\nDeterminant: " << std::setprecision(10) << determinant << "\n";
        return;
    }

    const Matrix first = choice == 7 ? readSquareMatrix() : readMatrix(choice <= 3 ? "First matrix" : "Matrix");
    const Matrix result = [&] {
        switch (choice) {
            case 1: return first + readSameSize(first);
            case 2: return first - readSameSize(first);
            case 3: return first * readMultiplier(first);
            case 4: return first * readNumbers("  Multiply by: ", 1)[0];
            case 5: return first.transpose();
            default: return first.inverse();
        }
    }();
    std::cout << "\nResult:\n" << result;
}

}  // namespace

int main() {
    std::cout << "Welcome to the Matrixulator!\n";
    try {
        while (true) {
            showMenu();
            const int choice = readInteger("Choice: ", 0, 7);
            if (choice == 0) {
                break;
            }
            try {
                calculate(choice);
            } catch (const std::logic_error& error) {
                // For example, the matrix has no inverse
                std::cout << "\nThat can't be done. " << error.what() << ".\n";
            }
        }
    } catch (const EndOfInput&) {
        std::cout << "\n";
    }
    std::cout << "I hope I was able to help!\n";
    return 0;
}
