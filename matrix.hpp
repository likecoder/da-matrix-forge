#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <iomanip>

// 异常类定义
class MatrixDimensionMismatch : public std::runtime_error {
public:
    explicit MatrixDimensionMismatch(const std::string& msg) : std::runtime_error(msg) {}
};

class SingularMatrix : public std::runtime_error {
public:
    explicit SingularMatrix(const std::string& msg) : std::runtime_error(msg) {}
};

class NonSquareMatrix : public std::runtime_error {
public:
    explicit NonSquareMatrix(const std::string& msg) : std::runtime_error(msg) {}
};

// 模板矩阵类
template <typename T>
class Matrix {
private:
    size_t rows_;          // 行数
    size_t cols_;          // 列数
    std::vector<T> data_; // 扁平化存储的矩阵数据

public:
    // 构造函数
    Matrix() : rows_(0), cols_(0) {}
    Matrix(size_t rows, size_t cols) : rows_(rows), cols_(cols), data_(rows * cols, T()) {}
    Matrix(size_t rows, size_t cols, const std::vector<T>& data) : rows_(rows), cols_(cols) {
        if (data.size() != rows * cols) {
            throw MatrixDimensionMismatch("数据大小与矩阵维度不匹配");
        }
        data_ = data;
    }

    // 静态方法：创建零矩阵
    static Matrix<T> zeros(size_t rows, size_t cols) {
        return Matrix<T>(rows, cols);
    }

    // 静态方法：创建单位矩阵
    static Matrix<T> identity(size_t n) {
        Matrix<T> mat(n, n);
        for (size_t i = 0; i < n; ++i) {
            mat(i, i) = T(1);
        }
        return mat;
    }

    // 元素访问：带边界检查的安全访问
    T& operator()(size_t row, size_t col) {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("矩阵元素访问越界");
        }
        return data_[row * cols_ + col];
    }

    const T& operator()(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("矩阵元素访问越界");
        }
        return data_[row * cols_ + col];
    }

    // 获取行数和列数
    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

    // 转置矩阵
    Matrix<T> transpose() const {
        Matrix<T> result(cols_, rows_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < cols_; ++j) {
                result(j, i) = (*this)(i, j);
            }
        }
        return result;
    }

    // 矩阵加法
    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw MatrixDimensionMismatch("矩阵加法：维度不匹配");
        }
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] + other.data_[i];
        }
        return result;
    }

    // 矩阵减法
    Matrix<T> operator-(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw MatrixDimensionMismatch("矩阵减法：维度不匹配");
        }
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] - other.data_[i];
        }
        return result;
    }

    // 标量乘法（矩阵 * 标量）
    Matrix<T> operator*(const T& scalar) const {
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] * scalar;
        }
        return result;
    }

    // 矩阵乘法
    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols_ != other.rows_) {
            throw MatrixDimensionMismatch("矩阵乘法：维度不匹配");
        }
        Matrix<T> result(rows_, other.cols_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t k = 0; k < cols_; ++k) {
                if ((*this)(i, k) != T(0)) {
                    for (size_t j = 0; j < other.cols_; ++j) {
                        result(i, j) += (*this)(i, k) * other(k, j);
                    }
                }
            }
        }
        return result;
    }

    // 计算方阵的行列式（使用LU分解）
    T determinant() const {
        if (rows_ != cols_) {
            throw NonSquareMatrix("行列式计算：必须是方阵");
        }
        Matrix<T> mat = *this;
        size_t n = rows_;
        T det = T(1);
        int sign = 1;

        for (size_t i = 0; i < n; ++i) {
            // 寻找主元
            size_t pivot = i;
            for (size_t j = i; j < n; ++j) {
                if (std::abs(mat(j, i)) > std::abs(mat(pivot, i))) {
                    pivot = j;
                }
            }

            if (mat(pivot, i) == T(0)) {
                return T(0); // 奇异矩阵
            }

            // 交换行
            if (pivot != i) {
                for (size_t j = 0; j < n; ++j) {
                    std::swap(mat(i, j), mat(pivot, j));
                }
                sign = -sign;
            }

            // 计算行列式
            det *= mat(i, i);

            // 消元
            for (size_t j = i + 1; j < n; ++j) {
                T factor = mat(j, i) / mat(i, i);
                for (size_t k = i + 1; k < n; ++k) {
                    mat(j, k) -= factor * mat(i, k);
                }
            }
        }

        return det * sign;
    }

    // 计算逆矩阵（使用增广矩阵法）
    Matrix<T> inverse() const {
        if (rows_ != cols_) {
            throw NonSquareMatrix("逆矩阵计算：必须是方阵");
        }
        size_t n = rows_;
        Matrix<T> mat(n, 2 * n);

        // 构造增广矩阵 [A | I]
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                mat(i, j) = (*this)(i, j);
            }
            mat(i, i + n) = T(1);
        }

        // 高斯-约当消元
        for (size_t i = 0; i < n; ++i) {
            // 寻找主元
            size_t pivot = i;
            for (size_t j = i; j < n; ++j) {
                if (std::abs(mat(j, i)) > std::abs(mat(pivot, i))) {
                    pivot = j;
                }
            }

            if (mat(pivot, i) == T(0)) {
                throw SingularMatrix("逆矩阵计算：奇异矩阵");
            }

            // 交换行
            if (pivot != i) {
                for (size_t j = 0; j < 2 * n; ++j) {
                    std::swap(mat(i, j), mat(pivot, j));
                }
            }

            // 归一化主元行
            T pivot_val = mat(i, i);
            for (size_t j = 0; j < 2 * n; ++j) {
                mat(i, j) /= pivot_val;
            }

            // 消去其他行的第i列
            for (size_t j = 0; j < n; ++j) {
                if (j != i) {
                    T factor = mat(j, i);
                    for (size_t k = 0; k < 2 * n; ++k) {
                        mat(j, k) -= factor * mat(i, k);
                    }
                }
            }
        }

        // 提取逆矩阵部分
        Matrix<T> inv(n, n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                inv(i, j) = mat(i, j + n);
            }
        }

        return inv;
    }

    // 高斯消元法求解线性方程组 Ax = b
    Matrix<T> solve(const Matrix<T>& b) const {
        if (rows_ != cols_) {
            throw NonSquareMatrix("线性方程组求解：系数矩阵必须是方阵");
        }
        if (rows_ != b.rows() || b.cols() != 1) {
            throw MatrixDimensionMismatch("线性方程组求解：右侧向量维度不匹配");
        }

        size_t n = rows_;
        Matrix<T> aug(n, n + 1);

        // 构造增广矩阵 [A | b]
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                aug(i, j) = (*this)(i, j);
            }
            aug(i, n) = b(i, 0);
        }

        // 前向消元
        for (size_t i = 0; i < n; ++i) {
            // 寻找主元
            size_t pivot = i;
            for (size_t j = i; j < n; ++j) {
                if (std::abs(aug(j, i)) > std::abs(aug(pivot, i))) {
                    pivot = j;
                }
            }

            if (aug(pivot, i) == T(0)) {
                throw SingularMatrix("线性方程组求解：系数矩阵奇异");
            }

            // 交换行
            if (pivot != i) {
                for (size_t j = 0; j < n + 1; ++j) {
                    std::swap(aug(i, j), aug(pivot, j));
                }
            }

            // 消去下方行的第i列
            for (size_t j = i + 1; j < n; ++j) {
                T factor = aug(j, i) / aug(i, i);
                for (size_t k = i; k < n + 1; ++k) {
                    aug(j, k) -= factor * aug(i, k);
                }
            }
        }

        // 回代求解
        Matrix<T> x(n, 1);
        for (int i = n - 1; i >= 0; --i) {
            T sum = T(0);
            for (size_t j = i + 1; j < n; ++j) {
                sum += aug(i, j) * x(j, 0);
            }
            x(i, 0) = (aug(i, n) - sum) / aug(i, i);
        }

        return x;
    }

    // 输入流运算符重载
    friend std::istream& operator>>(std::istream& is, Matrix<T>& mat) {
        is >> mat.rows_ >> mat.cols_;
        mat.data_.resize(mat.rows_ * mat.cols_);
        for (size_t i = 0; i < mat.data_.size(); ++i) {
            is >> mat.data_[i];
        }
        return is;
    }

    // 输出流运算符重载
    friend std::ostream& operator<<(std::ostream& os, const Matrix<T>& mat) {
        os << "[" << std::endl;
        for (size_t i = 0; i < mat.rows_; ++i) {
            os << "  [";
            for (size_t j = 0; j < mat.cols_; ++j) {
                os << std::setw(10) << std::setprecision(6) << mat(i, j);
                if (j != mat.cols_ - 1) {
                    os << ",";
                }
            }
            os << "]";
            if (i != mat.rows_ - 1) {
                os << ",";
            }
            os << std::endl;
        }
        os << "]" << std::endl;
        return os;
    }
};

#endif // MATRIX_HPP