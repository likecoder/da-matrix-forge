#ifndef MATRIX_H
#define MATRIX_H

#include "matrix_exception.h"
#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>

/**
 * 通用高性能矩阵运算库
 * 使用模板编程支持不同数据类型，扁平化一维数组存储以提高缓存效率
 */
template <typename T>
class Matrix {
private:
    size_t rows_;           // 矩阵行数
    size_t cols_;           // 矩阵列数
    std::vector<T> data_;   // 扁平化存储的矩阵数据

public:
    /**
     * 默认构造函数
     */
    Matrix() : rows_(0), cols_(0) {}

    /**
     * 构造指定大小的矩阵（默认初始化为0）
     */
    Matrix(size_t rows, size_t cols) : rows_(rows), cols_(cols), data_(rows * cols, T{}) {}

    /**
     * 从数据列表构建矩阵
     */
    Matrix(size_t rows, size_t cols, const std::vector<T>& data) : rows_(rows), cols_(cols), data_(data) {
        if (data.size() != rows * cols) {
            throw MatrixDimensionMismatchException("Data size does not match matrix dimensions");
        }
    }

    /**
     * 创建零矩阵
     */
    static Matrix<T> zeros(size_t rows, size_t cols) {
        return Matrix<T>(rows, cols, std::vector<T>(rows * cols, T{}));
    }

    /**
     * 创建单位矩阵
     */
    static Matrix<T> identity(size_t size) {
        Matrix<T> result(size, size);
        for (size_t i = 0; i < size; ++i) {
            result(i, i) = T(1);
        }
        return result;
    }

    /**
     * 获取矩阵行数
     */
    size_t rows() const { return rows_; }

    /**
     * 获取矩阵列数
     */
    size_t cols() const { return cols_; }

    /**
     * 安全元素访问（带边界检查）
     */
    T& at(size_t row, size_t col) {
        if (row >= rows_ || col >= cols_) {
            throw MatrixOutOfBoundsException("Matrix index out of bounds");
        }
        return data_[row * cols_ + col];
    }

    /**
     * 安全元素访问（const版本）
     */
    const T& at(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw MatrixOutOfBoundsException("Matrix index out of bounds");
        }
        return data_[row * cols_ + col];
    }

    /**
     * 运算符重载：直接访问元素（简写版本）
     */
    T& operator()(size_t row, size_t col) {
        return at(row, col);
    }

    /**
     * 运算符重载：直接访问元素（const版本）
     */
    const T& operator()(size_t row, size_t col) const {
        return at(row, col);
    }

    /**
     * 矩阵加法
     */
    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw MatrixDimensionMismatchException("Matrix dimensions do not match for addition");
        }

        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] + other.data_[i];
        }
        return result;
    }

    /**
     * 矩阵减法
     */
    Matrix<T> operator-(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw MatrixDimensionMismatchException("Matrix dimensions do not match for subtraction");
        }

        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] - other.data_[i];
        }
        return result;
    }

    /**
     * 矩阵标量乘法
     */
    Matrix<T> operator*(const T& scalar) const {
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] * scalar;
        }
        return result;
    }

    /**
     * 矩阵乘法
     */
    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols_ != other.rows_) {
            throw MatrixDimensionMismatchException("Matrix dimensions do not match for multiplication");
        }

        Matrix<T> result(rows_, other.cols_);
        
        // 矩阵乘法实现
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < other.cols_; ++j) {
                T sum = T{};
                for (size_t k = 0; k < cols_; ++k) {
                    sum += at(i, k) * other.at(k, j);
                }
                result.at(i, j) = sum;
            }
        }
        
        return result;
    }

    /**
     * 矩阵转置
     */
    Matrix<T> transpose() const {
        Matrix<T> result(cols_, rows_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < cols_; ++j) {
                result.at(j, i) = at(i, j);
            }
        }
        return result;
    }

    /**
     * 计算行列式（仅适用于方阵）
     */
    T determinant() const {
        if (rows_ != cols_) {
            throw NonSquareMatrixException("Determinant calculation requires a square matrix");
        }

        // 创建矩阵的副本用于高斯消元
        Matrix<T> mat = *this;
        
        // 高斯消元求上三角矩阵
        T det = T(1);
        for (size_t col = 0; col < cols_; ++col) {
            // 寻找主元
            size_t pivot_row = col;
            for (size_t row = col; row < rows_; ++row) {
                if (std::abs(mat.at(row, col)) > std::abs(mat.at(pivot_row, col))) {
                    pivot_row = row;
                }
            }

            // 如果主元为0，则行列式为0
            if (std::abs(mat.at(pivot_row, col)) < std::numeric_limits<T>::epsilon()) {
                return T(0);
            }

            // 交换行（如果需要）
            if (pivot_row != col) {
                det *= T(-1);
                for (size_t j = col; j < cols_; ++j) {
                    std::swap(mat.at(col, j), mat.at(pivot_row, j));
                }
            }

            // 更新行列式值
            det *= mat.at(col, col);

            // 消去下面的元素
            for (size_t row = col + 1; row < rows_; ++row) {
                T factor = mat.at(row, col) / mat.at(col, col);
                for (size_t j = col; j < cols_; ++j) {
                    mat.at(row, j) -= factor * mat.at(col, j);
                }
            }
        }

        return det;
    }

    /**
     * 求逆矩阵（仅适用于非奇异方阵）
     */
    Matrix<T> inverse() const {
        if (rows_ != cols_) {
            throw NonSquareMatrixException("Matrix inversion requires a square matrix");
        }

        // 创建增广矩阵 [A | I]
        size_t n = rows_;
        Matrix<T> aug(n, 2 * n);
        
        // 填充矩阵A部分
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                aug.at(i, j) = at(i, j);
            }
            // 填充单位矩阵I部分
            aug.at(i, i + n) = T(1);
        }

        // 执行高斯-约旦消元
        for (size_t col = 0; col < n; ++col) {
            // 寻找主元
            size_t pivot_row = col;
            for (size_t row = col; row < n; ++row) {
                if (std::abs(aug.at(row, col)) > std::abs(aug.at(pivot_row, col))) {
                    pivot_row = row;
                }
            }

            // 检查矩阵是否奇异
            if (std::abs(aug.at(pivot_row, col)) < std::numeric_limits<T>::epsilon()) {
                throw SingularMatrixException();
            }

            // 交换行
            if (pivot_row != col) {
                for (size_t j = col; j < 2 * n; ++j) {
                    std::swap(aug.at(col, j), aug.at(pivot_row, j));
                }
            }

            // 归一化主元行
            T pivot_val = aug.at(col, col);
            for (size_t j = col; j < 2 * n; ++j) {
                aug.at(col, j) /= pivot_val;
            }

            // 消去其他行
            for (size_t row = 0; row < n; ++row) {
                if (row != col) {
                    T factor = aug.at(row, col);
                    for (size_t j = col; j < 2 * n; ++j) {
                        aug.at(row, j) -= factor * aug.at(col, j);
                    }
                }
            }
        }

        // 提取逆矩阵部分
        Matrix<T> inv(n, n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                inv.at(i, j) = aug.at(i, j + n);
            }
        }

        return inv;
    }

    /**
     * 执行高斯消元，将矩阵转换为行阶梯形式
     * 返回值: 处理后的上三角矩阵
     */
    Matrix<T> gaussElimination() const {
        Matrix<T> mat = *this;
        size_t n = rows_;
        size_t m = cols_;

        for (size_t col = 0, row = 0; col < m && row < n; ++col) {
            // 寻找当前列的主元
            size_t pivot_row = row;
            for (size_t r = row; r < n; ++r) {
                if (std::abs(mat.at(r, col)) > std::abs(mat.at(pivot_row, col))) {
                    pivot_row = r;
                }
            }

            // 如果主元为0，跳过当前列
            if (std::abs(mat.at(pivot_row, col)) < std::numeric_limits<T>::epsilon()) {
                continue;
            }

            // 交换主元行
            for (size_t j = col; j < m; ++j) {
                std::swap(mat.at(row, j), mat.at(pivot_row, j));
            }

            // 消去下面的行
            for (size_t r = row + 1; r < n; ++r) {
                T factor = mat.at(r, col) / mat.at(row, col);
                for (size_t j = col; j < m; ++j) {
                    mat.at(r, j) -= factor * mat.at(row, j);
                }
            }

            ++row;
        }

        return mat;
    }

    /**
     * 求解线性方程组 Ax = b
     * 参数: b - 右侧向量
     * 返回值: 解向量 x
     */
    std::vector<T> solve(const std::vector<T>& b) const {
        if (rows_ != cols_) {
            throw NonSquareMatrixException("System matrix must be square for solving linear equations");
        }

        if (b.size() != rows_) {
            throw MatrixDimensionMismatchException("Vector size does not match matrix dimensions");
        }

        // 创建增广矩阵 [A | b]
        size_t n = rows_;
        Matrix<T> aug(n, n + 1);
        
        // 填充矩阵A部分
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                aug.at(i, j) = at(i, j);
            }
            // 填充向量b部分
            aug.at(i, n) = b[i];
        }

        // 执行高斯消元
        for (size_t col = 0, row = 0; col < n && row < n; ++col) {
            // 寻找主元
            size_t pivot_row = row;
            for (size_t r = row; r < n; ++r) {
                if (std::abs(aug.at(r, col)) > std::abs(aug.at(pivot_row, col))) {
                    pivot_row = r;
                }
            }

            // 检查矩阵是否奇异
            if (std::abs(aug.at(pivot_row, col)) < std::numeric_limits<T>::epsilon()) {
                throw SingularMatrixException("System matrix is singular, no unique solution exists");
            }

            // 交换行
            for (size_t j = col; j <= n; ++j) {
                std::swap(aug.at(row, j), aug.at(pivot_row, j));
            }

            // 消去下面的行
            for (size_t r = row + 1; r < n; ++r) {
                T factor = aug.at(r, col) / aug.at(row, col);
                for (size_t j = col; j <= n; ++j) {
                    aug.at(r, j) -= factor * aug.at(row, j);
                }
            }

            ++row;
        }

        // 回代求解
        std::vector<T> x(n);
        for (size_t i = n - 1; i < n; --i) {
            x[i] = aug.at(i, n);
            for (size_t j = i + 1; j < n; ++j) {
                x[i] -= aug.at(i, j) * x[j];
            }
            x[i] /= aug.at(i, i);
        }

        return x;
    }

    /**
     * 友元函数：输出流运算符重载
     */
    friend std::ostream& operator<<(std::ostream& os, const Matrix<T>& mat) {
        for (size_t i = 0; i < mat.rows_; ++i) {
            os << "[";
            for (size_t j = 0; j < mat.cols_; ++j) {
                os << std::setw(10) << mat.at(i, j);
                if (j < mat.cols_ - 1) {
                    os << ", ";
                }
            }
            os << "]" << std::endl;
        }
        return os;
    }

    /**
     * 友元函数：输入流运算符重载
     */
    friend std::istream& operator>>(std::istream& is, Matrix<T>& mat) {
        for (size_t i = 0; i < mat.rows_; ++i) {
            for (size_t j = 0; j < mat.cols_; ++j) {
                is >> mat.at(i, j);
            }
        }
        return is;
    }
};

/**
 * 标量乘法（标量在左）
 */
template <typename T>
Matrix<T> operator*(const T& scalar, const Matrix<T>& matrix) {
    return matrix * scalar;
}

#endif // MATRIX_H