#ifndef MATRIXCPP_LIBRARY_MATRIX_H
#define MATRIXCPP_LIBRARY_MATRIX_H

// ==============================================
// Конфигурация экспорта/импорта для DLL
// ==============================================
#if defined(_WIN32) || defined(_WIN64)
    #ifdef MATRIXDLL_EXPORTS
        #define MATRIXDLL_API __declspec(dllexport)
    #else
        #define MATRIXDLL_API __declspec(dllimport)
    #endif
#else
    #define MATRIXDLL_API
#endif

// ==============================================
// Версия библиотеки
// ==============================================
#define MATRIXDLL_VERSION_MAJOR 1
#define MATRIXDLL_VERSION_MINOR 0
#define MATRIXDLL_VERSION_PATCH 0
#define MATRIXDLL_VERSION "1.0.0"

// ==============================================
// Внешние зависимости (если есть)
// ==============================================
#include <iostream>
#include <ctime>
#include <fstream>
#include <string>
#include <sstream>

namespace OOP_Lab
{
    class MATRIXDLL_API Matrix {
    private:
        size_t row;
        size_t column;
        double** Arr;
        size_t swap_count = 0;

    public:
        Matrix() : row(0), column(0), Arr(nullptr) {}
        Matrix(size_t row, size_t column);

        Matrix(const Matrix& base);
        Matrix& operator=(const Matrix& base);

        Matrix(Matrix&& base) noexcept;
        Matrix& operator=(Matrix&& base) noexcept;

        ~Matrix();
        void clearARR() noexcept;

        double& operator()(size_t row, size_t column);
        const double& operator()(size_t row, size_t column) const;

        void fullFillMatrix(double value);
        void onesMatrix();
        void randomFill();

        Matrix operator*(double second_multiplier) const noexcept;
        Matrix operator/(double divider) const;

        Matrix operator*(const Matrix& second_multiplier) const;

        [[nodiscard]] Matrix transpose() const noexcept;
        Matrix& swap(size_t first_row, size_t second_row);
        [[nodiscard]] Matrix triangular() const;
        [[nodiscard]] double determinant() const;
        [[nodiscard]] Matrix inverse() const;

        [[nodiscard]] size_t getRow() const noexcept;
        [[nodiscard]] size_t getColumn() const noexcept;

        void setElement(size_t row, size_t column, double var = 1);
        [[nodiscard]] double getElement(size_t row, size_t column) const;

        void printConsole() const;
        void printTXT(std::string file_name) const;
        void printCSV(std::string file_name) const;
    };

    enum file_type { TXT, CSV };
    MATRIXDLL_API double stringToDouble(const std::string& str);

    MATRIXDLL_API Matrix readFile(std::string file_name, file_type type);
} // OOP_Lab

#define MATRIXDLL_USE using namespace OOP_Lab;

#endif //MATRIXCPP_LIBRARY_MATRIX_H

