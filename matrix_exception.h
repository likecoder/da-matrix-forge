#ifndef MATRIX_EXCEPTION_H
#define MATRIX_EXCEPTION_H

#include <stdexcept>
#include <string>

/**
 * 矩阵运算相关的异常基类
 */
class MatrixException : public std::runtime_error {
public:
    explicit MatrixException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * 矩阵维度不匹配异常
 */
class MatrixDimensionMismatchException : public MatrixException {
public:
    explicit MatrixDimensionMismatchException(const std::string& message)
        : MatrixException(message) {}
};

/**
 * 矩阵越界访问异常
 */
class MatrixOutOfBoundsException : public MatrixException {
public:
    explicit MatrixOutOfBoundsException(const std::string& message)
        : MatrixException(message) {}
};

/**
 * 奇异矩阵异常（不可逆矩阵）
 */
class SingularMatrixException : public MatrixException {
public:
    explicit SingularMatrixException(const std::string& message = "Matrix is singular and cannot be inverted")
        : MatrixException(message) {}
};

/**
 * 非方阵异常（用于行列式计算和矩阵求逆）
 */
class NonSquareMatrixException : public MatrixException {
public:
    explicit NonSquareMatrixException(const std::string& message = "Operation requires a square matrix")
        : MatrixException(message) {}
};

#endif // MATRIX_EXCEPTION_H